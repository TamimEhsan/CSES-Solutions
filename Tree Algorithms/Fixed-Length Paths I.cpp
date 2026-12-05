#include "bits/stdc++.h"
using namespace std;
#define FASTIO ios_base::sync_with_stdio(false);cin.tie(NULL); cout.tie(NULL);

const int N = 200005;
deque<long long>* dq[N];
vector<int> adj[N];

long long result;
int k;

int combine(deque<long long>* big,deque<long long>* small) {
    for(int i=0;i<small->size();i++) {
        if( k-i-2 >= 0 and k-i-2 < (int)big->size() ) {
            result += small->at(i) * big->at(k-i-2);
        }
    }

    for(int i=0;i<small->size();i++) {
        big->at(i) += small->at(i);
    }
}

void dfs(int u, int p) {

    for(auto v:adj[u]) {
        if( v == p ) continue;
        dfs(v, u);

        if( dq[u]->size() < dq[v]->size() ) {
            swap(dq[u],dq[v]);
        } 
        combine(dq[u], dq[v]);

    }

    dq[u]->push_front(1);
    if( dq[u]->size() > k ) {
        result += dq[u]->at(k);
    }
}

void solve() {
    int n;
    cin >> n >> k;
    for(int i=0;i<=n;i++) dq[i] = new deque<long long>();

    for(int i=0;i<n-1;i++) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);

    }
    
    dfs(1, 0);
    cout << result << endl;
}

int main() {
    FASTIO;
    solve();
}