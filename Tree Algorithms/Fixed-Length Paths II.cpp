#include "bits/stdc++.h"
using namespace std;
#define FASTIO ios_base::sync_with_stdio(false);cin.tie(NULL); cout.tie(NULL);

const int N = 200005;
deque<long long>* dq[N];
vector<int> adj[N];

long long result;
int k1,k2;

long long range_sum(deque<long long>* dq, int st, int en) {
    st = max(0,st);
    en = min((int)dq->size()-1,en);
    if( st > en or en >= dq->size() or st < 0 ) return 0;
    if( en == dq->size() - 1 ) return dq->at(st);
    return dq->at(st) - dq->at(en+1);
}

void combine(deque<long long>* big,deque<long long>* small) {
    for(int i=0;i<small->size();i++) {
        result += range_sum(small, i, i) * range_sum(big, k1-i-2, k2-i-2);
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

    if( dq[u]->size() ) dq[u]->push_front(dq[u]->front()+1);
    else dq[u]->push_front(1);
    result += range_sum(dq[u],k1,k2);
}

void solve() {
    int n;
    cin >> n >> k1 >> k2;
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