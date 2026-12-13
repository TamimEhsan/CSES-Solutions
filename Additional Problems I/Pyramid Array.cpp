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

void compress(int n, int ara[]) {
    set<int> st;
    map<int,int> id;
    int cnt = 0;
    for(int i=0;i<=n;i++) {
        st.insert(ara[i]);
    }
    for(auto s:st) id[s] = cnt++;
    for(int i=0;i<=n;i++) ara[i] = id[ara[i]];
}

void solve() {
    int n;
    cin >> n;
    int ara[n+2];
    long long ic[n+2] = {0};
    long long res = 0;
    for(int i=1;i<=n;i++) cin >> ara[i];

    compress(n,ara);

    for(int i=1;i<=n;i++) {
        ic[i] = sum(ara[i]+1,n);
        add(ara[i],1);
    }
    for(int i=0;i<N;i++) bit[i] = 0;
    
    for(int i=n;i>0;i--) {
        ic[i] = min(ic[i], sum(ara[i]+1,n));
        add(ara[i],1);
        res += ic[i];
    }

    cout<<res;
}

int main() {
    solve();
}
