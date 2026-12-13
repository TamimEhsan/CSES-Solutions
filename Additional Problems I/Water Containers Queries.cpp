#include<bits/stdc++.h>
using namespace std;

void solve() {
    int a, b, t;
    cin >> a >> b >> t;
    if( t% __gcd(a,b) != 0 or t > a ) cout<<"NO\n";
    else cout<<"YES\n";
}
 
int main() {
    int tc;
    cin >> tc;
    while(tc--) solve();
}

