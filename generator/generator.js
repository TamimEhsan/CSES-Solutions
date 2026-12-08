const fs = require('fs');
const path = require('path');
const ejs = require('ejs');

class CSESStaticGenerator {
    constructor(options = {}) {
        this.basePath = options.basePath || 'generator';
        this.dataPath = options.dataPath || 'data.json';
        this.dataPath = path.join(this.basePath, this.dataPath);
        this.topicsPath = options.topicsPath || './topics';
        this.topicsPath = path.join(this.basePath, this.topicsPath);
        this.outputPath = options.outputPath || './dist';
        // this.outputPath = path.join(this.basePath, this.outputPath);
        this.templatesPath = options.templatesPath || 'templates';
        this.templatesPath = path.join(this.basePath, this.templatesPath);
        this.assetsPath = options.assetsPath || 'assets';
        this.assetsPath = path.join(this.basePath, this.assetsPath);
        this.baseUrl = options.baseUrl || 'https://tamimehsan.github.io/CSES-Solutions';

        this.data = null;
        this.templates = {};
        this.marked = null;
    }

    async init() {
        // Load marked module
        const markedModule = await import('marked');
        this.marked = markedModule.marked;
        
        // Create output directory if it doesn't exist
        if (!fs.existsSync(this.outputPath)) {
            fs.mkdirSync(this.outputPath, { recursive: true });
        }
        
        // Load data
        this.loadData();
        
        // Load templates
        this.loadTemplates();
        
        // Generate site
        this.generateSite();
    }

    loadData() {
        try {
            const dataContent = fs.readFileSync(this.dataPath, 'utf8');
            this.data = JSON.parse(dataContent);
            
            // Check solved status based on file existence
            this.checkSolvedStatus();
            
            console.log(`✓ Loaded data with ${this.data.topics.length} topics`);
        } catch (error) {
            console.error('Error loading data:', error.message);
            process.exit(1);
        }
    }

    checkSolvedStatus() {
        this.data.topics.forEach(topic => {
            topic.problems.forEach(problem => {
                const problemPath = path.join(this.topicsPath, topic.id, problem.id);
                // Available code files, e.g. "Missing Number.cpp" and variants like "Missing Number.Sorting.cpp"
                problem.codeLanguages = this.findCodeFiles(topic.name, problem.name);
                problem.solved = problem.codeLanguages.length > 0;
                problem.hasHints = fs.existsSync(path.join(problemPath, 'hints.md'));
                problem.hasSolution = fs.existsSync(path.join(problemPath, 'solution.md'));
                problem.hasDescription = fs.existsSync(path.join(problemPath, 'description.md'));
                
                // console.log(`Problem ${problem.id} (${problem.name}) in (${problemPath} and ${solutionPath}) solved status: ${problem.solved}`);
                // console.log(`  - Hints available: ${problem.hasHints}`);
                // console.log(`  - Solution available: ${problem.hasSolution}`);
                // console.log(`  - Description available: ${problem.hasDescription}`);
            });
        });
    }

    /**
     * Find a problem's solution files in its topic folder.
     *   "<Problem Name>.<ext>"            main solution, labelled "C++"
     *   "<Problem Name>.<Variant>.<ext>"  extra solution, labelled "C++ (Variant)"
     * Ordered by language (C++, Java, Python), main solution first, then variants A-Z.
     */
    findCodeFiles(topicDir, problemName) {
        const languages = [
            { ext: 'cpp', name: 'C++', lang: 'cpp' },
            { ext: 'java', name: 'Java', lang: 'java' },
            { ext: 'py', name: 'Python', lang: 'python' },
        ];
        if (!this.dirCache) this.dirCache = new Map();
        if (!this.dirCache.has(topicDir)) {
            this.dirCache.set(topicDir, fs.existsSync(topicDir) ? fs.readdirSync(topicDir) : []);
        }

        const escaped = problemName.replace(/[.*+?^${}()|[\]\\]/g, '\\$&');
        const pattern = new RegExp(`^${escaped}(?:\\.([^.]+))?\\.(cpp|java|py)$`);
        const slug = s => s.toLowerCase().replace(/\+/g, 'p').replace(/[^a-z0-9]+/g, '-').replace(/^-|-$/g, '');

        const files = [];
        for (const file of this.dirCache.get(topicDir)) {
            const m = file.match(pattern);
            if (!m) continue;
            const language = languages.find(l => l.ext === m[2]);
            const variant = m[1] || null;
            files.push({
                name: variant ? `${language.name} (${variant})` : language.name,
                file,
                lang: language.lang,
                ext: language.ext,
                variant,
                variantSlug: variant ? slug(variant) : null,
                id: slug(language.name) + (variant ? `-${slug(variant)}` : ''),
            });
        }
        return files.sort((a, b) =>
            languages.findIndex(l => l.ext === a.ext) - languages.findIndex(l => l.ext === b.ext) ||
            (a.variant === null ? -1 : b.variant === null ? 1 : a.variant.localeCompare(b.variant)));
    }

    loadTemplates() {
        const templateFiles = ['base.ejs', 'home.ejs', 'topic.ejs', 'problem.ejs'];
        
        templateFiles.forEach(file => {
            try {
                const templatePath = path.join(this.templatesPath, file);
                const templateName = path.basename(file, '.ejs');
                this.templates[templateName] = fs.readFileSync(templatePath, 'utf8');
                console.log(`✓ Loaded template: ${templateName}`);
            } catch (error) {
                console.error(`Error loading template ${file}:`, error.message);
                process.exit(1);
            }
        });
    }

    generateSite() {
        console.log('🚀 Generating static site...\n');
        
        // Generate home page
        this.generateHomePage();
        
        // Generate topic pages
        this.data.topics.forEach(topic => {
            this.generateTopicPage(topic);
            
            // Generate problem pages
            topic.problems.forEach(problem => {
                this.generateProblemPage(topic, problem);
            });
        });
        
        // Copy static assets
        this.copyStaticAssets();
        
        console.log(`\n✅ Site generated successfully in ${this.outputPath}`);
        this.printSummary();
    }

    getTopicIcon(topicId) {
        const iconMap = {
            'introductory-problems': 'fa-rocket',
            'sorting-and-searching': 'fa-sort',
            'dynamic-programming': 'fa-layer-group',
            'graph-algorithms': 'fa-project-diagram',
            'range-queries': 'fa-chart-bar',
            'tree-algorithms': 'fa-tree',
            'mathematics': 'fa-square-root-alt',
            'string-algorithms': 'fa-font',
            'geometry': 'fa-shapes',
            'advanced-techniques': 'fa-brain',
            'sliding-window-problems': 'fa-window-maximize',
            'interactive-problems': 'fa-gamepad',
            'bitwise-operations': 'fa-microchip',
            'construction-problems': 'fa-hammer',
            'advanced-graph-problems': 'fa-network-wired',
            'counting-problems': 'fa-calculator',
            'additional-problems-i': 'fa-puzzle-piece',
            'additional-problems-ii': 'fa-puzzle-piece'
        };
        return iconMap[topicId] || 'fa-code';
    }

    generateHomePage() {
        const topicsWithStats = this.data.topics.map(topic => {
            const totalProblems = topic.problems.length;
            const solvedProblems = topic.problems.filter(p => p.solved).length;
            const progress = totalProblems > 0 ? (solvedProblems / totalProblems) * 100 : 0;

            return {
                ...topic,
                totalProblems,
                solvedProblems,
                progress: Math.round(progress),
                icon: this.getTopicIcon(topic.id)
            };
        });

        const stats = {
            totalTopics: this.data.topics.length,
            totalProblems: this.data.topics.reduce((sum, t) => sum + t.problems.length, 0),
            totalSolved: this.data.topics.reduce((sum, t) => sum + t.problems.filter(p => p.solved).length, 0)
        };

        const content = ejs.render(this.templates.home, {
            topics: topicsWithStats,
            stats
        });

        const html = ejs.render(this.templates.base, {
            title: 'CSES Solutions',
            description: 'Comprehensive solutions and explanations for CSES Problem Set - competitive programming practice problems with detailed analysis.',
            keywords: 'CSES, competitive programming, algorithms, data structures, programming solutions, CSES Problem Set, CSES solutions, CSES practice problems',
            canonicalUrl: this.baseUrl + '/',
            breadcrumb: '<li class="breadcrumb-item active">Home</li>',
            content,
            cssPath: 'style.css',
            jsPath: 'script.js',
            homePath: 'index.html'
        });

        fs.writeFileSync(path.join(this.outputPath, 'index.html'), html);
        console.log('✓ Generated home page');
    }

    generateTopicPage(topic) {
        const topicDir = path.join(this.outputPath, topic.id);
        if (!fs.existsSync(topicDir)) {
            fs.mkdirSync(topicDir, { recursive: true });
        }

        const totalProblems = topic.problems.length;
        const solvedProblems = topic.problems.filter(p => p.solved).length;
        const progress = totalProblems > 0 ? (solvedProblems / totalProblems) * 100 : 0;

        const content = ejs.render(this.templates.topic, {
            topic: {
                ...topic,
                icon: this.getTopicIcon(topic.id)
            },
            problems: topic.problems,
            stats: {
                totalProblems,
                solvedProblems,
                progress: Math.round(progress)
            }
        });

        const html = ejs.render(this.templates.base, {
            title: `${topic.name} - CSES Solutions`,
            description: `${topic.name} problems from CSES Problem Set with detailed solutions and explanations.`,
            keywords: `CSES, competitive programming, algorithms, data structures, programming solutions, ${topic.name}, ${topic.name} problems, ${topic.name} solutions`,
            canonicalUrl: `${this.baseUrl}/${topic.id}/`,
            breadcrumb: `<li class="breadcrumb-item"><a href="../index.html">Home</a></li><li class="breadcrumb-item active">${topic.name}</li>`,
            content,
            cssPath: '../style.css',
            jsPath: '../script.js',
            homePath: '../index.html'
        });

        fs.writeFileSync(path.join(topicDir, 'index.html'), html);
        console.log(`✓ Generated topic page: ${topic.name}`);
    }

    generateProblemPage(topic, problem) {
        const problemDir = path.join(this.outputPath, topic.id, problem.id);
        if (!fs.existsSync(problemDir)) {
            fs.mkdirSync(problemDir, { recursive: true });
        }

        // Load problem content
        const problemContent = this.loadProblemContent(topic, problem);
        
        // Build tabs array
        const tabs = [];
        if (problemContent.description) tabs.push({ id: 'description', name: 'Description' });
        if (problemContent.hints) tabs.push({ id: 'hints', name: 'Hints' });
        if (problemContent.solution) tabs.push({ id: 'solution', name: 'Solution' });
        if (problemContent.code && Object.keys(problemContent.code).length > 0) tabs.push({ id: 'code', name: 'Code' });

        const content = ejs.render(this.templates.problem, {
            problem,
            topic,
            tabs,
            content: problemContent
        });

        const html = ejs.render(this.templates.base, {
            title: `${problem.name} - CSES Solutions`,
            description: `Solution and explanation for ${problem.name} from CSES Problem Set.`,
            keywords: `CSES, competitive programming, algorithms, data structures, programming solutions, ${problem.name}, Solution for ${problem.name}, ${problem.name} solution, ${problem.name} CSES solution`,
            canonicalUrl: `${this.baseUrl}/${topic.id}/${problem.id}/`,
            breadcrumb: `<li class="breadcrumb-item"><a href="../../index.html">Home</a></li><li class="breadcrumb-item"><a href="../index.html">${topic.name}</a></li><li class="breadcrumb-item active">${problem.name}</li>`,
            content,
            cssPath: '../../style.css',
            jsPath: '../../script.js',
            homePath: '../../index.html'
        });

        fs.writeFileSync(path.join(problemDir, 'index.html'), html);
        // console.log(`  ✓ Generated problem page: ${problem.name}`);
    }

    loadProblemContent(topic, problem) {
        const problemPath = path.join(this.topicsPath, topic.id, problem.id);
        const solutionPath = path.join(topic.name, "");
        const content = {};

        // Load description
        if (problem.hasDescription) {
            console.log(`Loading description for ${problem.id}...`);
            try {
                const descPath = path.join(problemPath, 'description.md');
                content.description = this.marked(fs.readFileSync(descPath, 'utf8'));
            } catch (error) {
                content.description = '<p>Description not available.</p>';
            }
        }

        // Load hints
        if (problem.hasHints) {
            try {
                const hintsPath = path.join(problemPath, 'hints.md');
                content.hints = this.marked(fs.readFileSync(hintsPath, 'utf8'));
            } catch (error) {
                content.hints = '<p>Hints not available.</p>';
            }
        }

        // Load solution
        if (problem.hasSolution) {
            try {
                const solutionPath = path.join(problemPath, 'solution.md');
                content.solution = this.marked(fs.readFileSync(solutionPath, 'utf8'));
            } catch (error) {
                content.solution = '<p>Solution not available.</p>';
            }
        }

        // Load code files
        if (problem.codeLanguages.length > 0) {
            content.code = {};
            problem.codeLanguages.forEach(lang => {
                try {
                    const codePath = path.join(solutionPath, lang.file);
                    const codeContent = fs.readFileSync(codePath, 'utf8');
                    content.code[lang.name] = {
                        content: this.escapeHtml(codeContent),
                        language: lang.lang,
                        id: lang.id,
                        filename: `${problem.id}${lang.variantSlug ? '-' + lang.variantSlug : ''}.${lang.ext}`
                    };
                } catch (error) {
                    console.warn(`Warning: Could not load ${lang.file} for ${problem.id}`);
                }
            });
        }

        return content;
    }

    escapeHtml(text) {
        const map = {
            '&': '&amp;',
            '<': '&lt;',
            '>': '&gt;',
            '"': '&quot;',
            "'": '&#039;'
        };
        return text.replace(/[&<>"']/g, m => map[m]);
    }

    copyStaticAssets() {
        // Copy all files from assets directory to output directory
        if (fs.existsSync(this.assetsPath)) {
            this.copyDirectory(this.assetsPath, this.outputPath);
            // const files = fs.readdirSync(this.assetsPath, { withFileTypes: true });
            
            // files.forEach(file => {
            //     const sourcePath = path.join(this.assetsPath, file.name);
            //     const targetPath = path.join(this.outputPath, file.name);
                
            //     if (file.isFile()) {
            //         fs.copyFileSync(sourcePath, targetPath);
            //     } else if (file.isDirectory()) {
            //         // Recursively copy directories
            //         this.copyDirectory(sourcePath, targetPath);
            //     }
            // });
        }
        
        console.log('✓ Copied static assets');
    }

    copyDirectory(source, target) {
        if (!fs.existsSync(target)) {
            fs.mkdirSync(target, { recursive: true });
        }
        
        const files = fs.readdirSync(source, { withFileTypes: true });
        
        files.forEach(file => {
            const sourcePath = path.join(source, file.name);
            const targetPath = path.join(target, file.name);
            
            if (file.isFile()) {
                fs.copyFileSync(sourcePath, targetPath);
            } else if (file.isDirectory()) {
                this.copyDirectory(sourcePath, targetPath);
            }
        });
    }

    printSummary() {
        const totalProblems = this.data.topics.reduce((sum, t) => sum + t.problems.length, 0);
        const totalSolved = this.data.topics.reduce((sum, t) => sum + t.problems.filter(p => p.solved).length, 0);
        
        console.log('\n📊 Site Summary:');
        console.log(`   Topics: ${this.data.topics.length}`);
        console.log(`   Problems: ${totalProblems}`);
        console.log(`   Solved: ${totalSolved}`);
        console.log(`   Progress: ${Math.round((totalSolved / totalProblems) * 100)}%`);
        console.log(`\n🌐 Site generated in: ${path.resolve(this.outputPath)}`);
    }
}

// Usage example and CLI
if (require.main === module) {
    (async () => {
        const args = process.argv.slice(2);
        const options = {};
        
        // Parse command line arguments
        for (let i = 0; i < args.length; i += 2) {
            const key = args[i].replace('--', '');
            const value = args[i + 1];
            options[key] = value;
        }
        
        console.log('🏗️  CSES Static Site Generator\n');
        
        try {
            const generator = new CSESStaticGenerator(options);
            await generator.init();
        } catch (error) {
            console.error('Error generating site:', error.message);
            process.exit(1);
        }
    })();
}

module.exports = CSESStaticGenerator;