#include<bits/stdc++.h>
using namespace std;

const int N = 200005;
const int MOD = 1000000007;

int pow2[N];

void prec() {
    pow2[0] = 1;
    for(int i=1;i<N;i++) {
        pow2[i] = (pow2[i-1]*2)%MOD;
    }
}

void solve() {
    int n;
    cin >> n;
    int freq[n+1] = {0}, res[n+1] = {0};
    for(int i=0;i<n;i++) {
        int a; cin >> a;
        freq[a]++;
    }
    
    for(int i=n;i>0;i--) {
        int f = 0;
        int sub = 0;
        for(int j=i;j<=n;j+=i) {
            f += freq[j];
            sub = (sub+res[j])%MOD;
        }
        res[i] = (pow2[f] - 1 - sub + MOD)%MOD;
    }
    for(int i=1;i<=n;i++) cout<<res[i]<<" ";
    
}
 
int main() {
    prec();
   
    solve();
 
    return 0;
}