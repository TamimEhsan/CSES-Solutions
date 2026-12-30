#include<bits/stdc++.h>
using namespace std;

const int N = 200005;
int parent[N];
int sz[N];

void make_set(int n) {
    for(int i=1;i<=n;i++) {
        parent[i] = i;
        sz[i] = 1;
    }
}

int find_set(int u) {
    if (u == parent[u])
        return u;
    return parent[u] = find_set(parent[u]);
}

void union_sets(int a, int b) {
    a = find_set(a);
    b = find_set(b);
    if (a != b) {
        parent[b] = a;
        sz[a] += sz[b];
    }
}

void solve() {
    int n;
    cin>>n;
    make_set(n);
    vector<array<int,3>> edges;
    for(int i=0;i<n-1;i++) {
        int u,v,w;
        cin>>u>>v>>w;
        edges.push_back({w,u,v});
    }
    sort(edges.begin(),edges.end());
    reverse(edges.begin(),edges.end());

    long long result = 0;
    for(auto [w,u,v]:edges) {
        int pu = find_set(u);
        int pv = find_set(v);
        result += (long long)w*sz[pu]*sz[pv];
        union_sets(u,v);
    }
    cout<<result;
}
 
int main() {
    
    solve();
 
    return 0;
}

