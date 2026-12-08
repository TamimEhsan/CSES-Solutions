#!/usr/bin/env node
/**
 * Sync problem tags from README.md into generator/data.json.
 *
 * README rows look like:
 *   | ✔ | Movie Festival II | `Greedy Scheduling` `Binary Search` | [Code](...) |
 * Each backtick-quoted span is one tag, so multi-word tags stay intact.
 * A slash between tags, `Centroid Decomposition` / `Small to Large`, is kept as
 * its own "/" tag: ["Centroid Decomposition", "/", "Small to Large"].
 *
 * Rules:
 *   - A problem with tags in the README gets exactly those tags.
 *   - A problem with an empty tag cell keeps the tags it already has.
 *
 * Usage:
 *   node generator/sync-tags.js          update data.json in place
 *   node generator/sync-tags.js --check  exit 1 if data.json is out of sync (no write)
 */
const fs = require('fs');
const path = require('path');

const root = path.resolve(__dirname, '..');
const readmePath = path.join(root, 'README.md');
const dataPath = path.join(__dirname, 'data.json');
const checkOnly = process.argv.includes('--check');

function parseReadme(text) {
    const rows = new Map(); // "Topic\u0000Problem" -> tags[]
    let topic = null;
    for (const line of text.split(/\r?\n/)) {
        const heading = line.match(/^##\s+(.+?)\s*$/);
        if (heading) {
            topic = heading[1];
            continue;
        }
        // | status | name | tags | link |
        const cells = line.split('|').map(c => c.trim());
        if (cells.length < 6 || !/\[Code\]/.test(cells[4])) continue;
        const name = cells[2];
        // A bare slash between tags (`A` / `B`, meaning "A or B") is kept as its own "/" tag.
        const tags = [...cells[3].matchAll(/`([^`]+)`|\//g)]
            .map(m => (m[1] !== undefined ? m[1].trim() : '/'))
            .filter(Boolean);
        rows.set(`${topic}\u0000${name}`, { topic, name, tags });
    }
    return rows;
}

const raw = fs.readFileSync(dataPath, 'utf8');
const data = JSON.parse(raw);
const rows = parseReadme(fs.readFileSync(readmePath, 'utf8'));

const changes = [];
const seen = new Set();
for (const topic of data.topics) {
    for (const problem of topic.problems) {
        const key = `${topic.name}\u0000${problem.name}`;
        const row = rows.get(key);
        if (!row) continue;
        seen.add(key);
        if (row.tags.length === 0) continue; // keep existing tags
        if (JSON.stringify(row.tags) !== JSON.stringify(problem.tags)) {
            changes.push(`${topic.name} / ${problem.name}: ${JSON.stringify(problem.tags)} -> ${JSON.stringify(row.tags)}`);
            problem.tags = row.tags;
        }
    }
}

const unmatched = [...rows.entries()].filter(([k]) => !seen.has(k)).map(([, r]) => `${r.topic} / ${r.name}`);
if (unmatched.length) {
    console.warn(`⚠ ${unmatched.length} README row(s) have no matching problem in data.json:`);
    unmatched.forEach(u => console.warn(`  - ${u}`));
}

changes.forEach(c => console.log(`  ${c}`));
if (changes.length === 0) {
    console.log('✓ Tags already in sync');
    process.exit(0);
}

if (checkOnly) {
    console.error(`✗ ${changes.length} problem(s) have tags out of sync. Run: npm run sync-tags`);
    process.exit(1);
}

// Keep the file's existing line endings and trailing-newline style.
const eol = raw.includes('\r\n') ? '\r\n' : '\n';
let out = JSON.stringify(data, null, 2).replace(/\n/g, eol);
if (/\r?\n$/.test(raw)) out += eol;
fs.writeFileSync(dataPath, out);
console.log(`✓ Updated tags for ${changes.length} problem(s) in data.json`);
