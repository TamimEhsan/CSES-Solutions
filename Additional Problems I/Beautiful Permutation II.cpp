#include<bits/stdc++.h>
using namespace std;
int base[10][10];

void prec() {
    for(int n=4;n<=9;n++) {
        for(int i=0;i<n;i++) base[n][i] = i+1;
        auto pos = [&] () {
            for(int i=1;i<n;i++) if( abs(base[n][i]-base[n][i-1]) == 1 ) return false;
            return true;
        };
        do {
            if( pos() ) {
                break;
            }
        } while(next_permutation (base[n],base[n]+n));
    }
}
void solve() {
    int n;
    cin >> n;
    if( n == 1 ) {
        cout << 1 <<endl; return;
    } else if( n == 2 or n == 3 ) {
        cout<<"NO SOLUTION"; return;
    }
    
    int offset = 0;
    while( n >= 9) {
        for(int i=0;i<5;i++) cout<<base[5][i]+offset<<" ";
        offset += 5;
        n-=5;
    }
    for(int i=0;i<n;i++) cout<<base[n][i]+offset<<" ";

}
 
int main() {
    prec();
    solve();
 
    return 0;
}
