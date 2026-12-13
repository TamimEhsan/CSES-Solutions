#include "bits/stdc++.h"
using namespace std;

const int N = 2e5+5;
const int mod = 1e9+7;

// DSU start
int parent[N];
int sz[N];
void Dsu(int n){
    for(int i=0;i<=n;i++) {
        parent[i] = i;
        sz[i] = 1;
    }
}

int Find(int v) {
    if (v == parent[v])
        return v;
    return parent[v] = Find(parent[v]);
}

void Union(int a, int b) {
    a = Find(a);
    b = Find(b);
    if (a != b) {
        parent[b] = a;
        sz[a]+=sz[b];
    }
}

// DSU end

vector<pair<int,int>> prime_factorize(int x) {
	vector<pair<int,int>> res;
	for (int i = 2; i * i <= x; i++) {
		int freq = 0;
		while (x % i == 0) {
			x /= i;
			freq++;
		}

		if (freq > 0) { res.push_back({i, freq}); }
	}

	if (x > 1) { res.push_back({x, 1}); }

	return res;
}

int lcm_mod(vector<int> nums) {
    map<int,int> mx_freq;
    for(auto num:nums) {
        auto factors = prime_factorize(num);
        for(auto [p,f]:factors) mx_freq[p] = max(mx_freq[p],f);
    }
    long long lcm = 1;
    for(auto [p,f]:mx_freq) for(int i=0;i<f;i++) lcm = (lcm*p)%mod;
    return lcm;
}

void solve() {
    int n,a;
    cin>>n;
    
    Dsu(n);
    for(int i=1;i<=n;i++) {
        cin >> a;
        Union(i,a);
    }
    
    vector<int> cycles;
    for(int i=1;i<=n;i++) {
        if( Find(i) != i ) continue;
        cycles.push_back(sz[i]);
    }
    cout << lcm_mod(cycles);
}

int main() {
    solve();
}