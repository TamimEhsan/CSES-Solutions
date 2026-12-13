#include<bits/stdc++.h>
using namespace std;
 

vector<int> manacher_odd(string s) {
    int n = s.size();
    s = "$" + s + "^";
    vector<int> p(n + 2);
    int l = 0, r = 1;
    for(int i = 1; i <= n; i++) {
        if(i <= r) {
            p[i] = min(r - i, p[l + (r - i)]);
        }
        while(s[i - p[i]] == s[i + p[i]]) {
            p[i]++;
        }
        if(i + p[i] > r) {
            l = i - p[i], r = i + p[i];
        }
    }
    return vector<int>(begin(p) + 1, end(p) - 1);
}

vector<int> manacher(string s) {
    string t;
    for(auto c: s) {
        t += string("#") + c;
    }
    auto res = manacher_odd(t + "#");
    return res;
}

void solve() {
    string s;
    cin >> s;
    vector<int> palindromes = manacher(s);
    vector<int> ends (palindromes.size(),-1);
    for(int i=0;i<palindromes.size();i++) {
        ends[i+palindromes[i]-1] = max(ends[i+palindromes[i]-1],palindromes[i]);
    }
    for(int i=(int)ends.size()-2;i>=0;i--) {
        ends[i] = max(ends[i+1]-1,ends[i]);
    } 
    for(int i=1;i<ends.size();i+=2) {
        cout<<ends[i]<<" ";
    }

}
 
int main() {
    int tc = 1;
    // cin>>tc;
    while(tc--)
        solve();
 
    return 0;
}
