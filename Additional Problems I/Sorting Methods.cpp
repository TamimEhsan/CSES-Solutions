#include<bits/stdc++.h>
using namespace std;

const int N = 200005;
long long bit[N];

long long sum(int r) {
    int ret = 0;
    for (; r >= 0; r = (r & (r + 1)) - 1)
        ret += bit[r];
    return ret;
}

long long sum(int l, int r) { return sum(r) - sum(l - 1); }
void add(int idx, int delta) { for (; idx < N; idx = idx | (idx + 1)) bit[idx] += delta;}

long long inversion_count(int n,int ara[]) {
    long long count = 0;
    for(int i=1;i<=n;i++) {
        count+=sum(ara[i],n);
        add(ara[i],1);
    }
    return count;
}

int parent[N];

void make_set(int n) {
    for(int i=1;i<=n;i++) parent[i] = i;
}
int find_set(int v) {
    if (v == parent[v])
        return v;
    return parent[v] = find_set(parent[v]);
}

void union_sets(int a, int b) {
    a = find_set(a);
    b = find_set(b);
    if (a != b)
        parent[b] = a;
}

int dsu_count(int n,int ara[]) {
    make_set(n);
    for(int i=1;i<=n;i++) union_sets(i,ara[i]);
    int sets = 0;
    for(int i=1;i<=n;i++) if(  find_set(i) == i) sets++;
    return sets;
}

int lis(int n, int ara[]) {
    vector<int> v;
    for(int i=1;i<=n;i++){
        if( v.empty() || v.back() <ara[i] ) v.push_back(ara[i]);
        else *lower_bound(v.begin(),v.end(),ara[i]) = ara[i];
    }
    return v.size();
}

int bring_front(int n,int ara[]) {
    int cur = n;
    for(int i=n;i>0;i--) {
        if( ara[i] == cur ) {
            cur--;
        }
    }
    return cur;
}

void solve() {
    int n;
    cin>>n;
    int ara[n+1];
    for(int i=1;i<=n;i++) cin>>ara[i];
    cout<<inversion_count(n,ara)<<" ";
    cout<<n-dsu_count(n,ara)<<" ";
    cout<<n-lis(n,ara)<<" ";
    cout<<bring_front(n,ara)<<" ";

}
 
int main() {
    solve();
}

/*
number of inversion
dsu
n - longest increasing subsequence
*/