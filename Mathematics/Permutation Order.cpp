#include "bits/stdc++.h"
using namespace std;

long long factorial[21];
void prec() {
    factorial[0] = 1;
    for(int i=1;i<21;i++) factorial[i] = factorial[i-1]*i;
}
void solve_t1() {
    int n;
    long long K;
    cin >> n >> K;

    int used[n+1] = {0};
    auto get_kth = [&](int k) {
        for(int i=1;i<=n;i++) {
            if(used[i] != 0) continue;
            k--;
            if( k == 0 ) {
                used[i] = 1;
                return i;
            }
        }
        return 0;
    };

    for(int i=1;i<=n;i++) {
        int k = (K+factorial[n-i]-1) / factorial[n-i]; 
        cout << get_kth(k)<<" ";
        K -= (k-1)*factorial[n-i];
    }
    cout<<endl;
}

void solve_t2() {
    int n;
    cin >> n;
    int perm[n+1];
    for(int i=1;i<=n;i++) cin >> perm[i];
    // cout<<0<<endl; return;
    int used[n+1] = {0};
    auto get_index = [&](int v) {
        int ind = 0;
        for(int i=1;i<=v;i++) {
            if(used[i] == 0) ind++;
        }
        used[v] = 1;
        return ind;
    };

    long long k = 0;
    for(int i=1;i<=n;i++) {
        int ind = get_index(perm[i]);
        k += (ind-1)*factorial[n-i];
    }
    cout<<k+1<<endl;
}

void solve() {
    int t;
    cin >> t;
    if(t == 1) solve_t1();
    else solve_t2();
}

int main() {
    prec();
    int tc;
    cin >> tc;
    while(tc--) solve();
}