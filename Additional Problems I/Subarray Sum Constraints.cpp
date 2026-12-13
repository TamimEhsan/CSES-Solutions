#include<bits/stdc++.h>
using namespace std;
 
const int N = 5005;
long long rangess[N][N];
void solve() {
    int n,m;
    cin>>n>>m;
    for(int i=0;i<=n;i++) for(int j=0;j<=n;j++) rangess[i][j] = LONG_MAX;
    for(int i=0;i<m;i++) {
        int l,r,s;
        cin>>l>>r>>s;
        if( rangess[r][l] != LONG_MAX and rangess[r][l] != s ) {
            cout<<"NO"; return;
        }
        rangess[r][l] = s;
    }
    for(int i=n;i>0;i--) {
        int prev = 0;
        for(int j=1;j<=i;j++) {
            if( rangess[i][j] == LONG_MAX ) {
                continue;
            }
            if(prev == 0) {
                prev = j; continue;
            }
            if( rangess[j - 1][prev] != LONG_MAX and 
                    rangess[j - 1][prev] != rangess[i][prev] - rangess[i][j] ) {
                cout<<"NO"; return;
            }
            rangess[j - 1][prev] = rangess[i][prev] - rangess[i][j];
            prev = j;
        }
    }
    cout<<"YES\n";
    vector<long long> cumsum (n+1,0);
    for(int i=1;i<=n;i++) {
        cumsum[i] = cumsum[i-1];
        for(int j = i;j > 0;j--) {
            if( rangess[i][j] == LONG_MAX ) continue;
            long long req = rangess[i][j] - (cumsum[i-1] - cumsum[j-1]);
            cumsum[i] += req;
            break;
        }
    }
    for(int i=1;i<=n;i++) cout<<cumsum[i]-cumsum[i-1]<<" ";
}
 
 
int main() {
    int tc = 1;
    // cin>>tc;
    while(tc--)
        solve();
 
    return 0;
}