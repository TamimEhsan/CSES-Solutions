#include<bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin>>n;
    long long sum = 0;
    for(int i=0;i<n-1;i++) {
        int a;
        cin >> a;
        sum += a;
    }
    
    cout << (long long) n*(n+1)/2 - sum;
}

int main(){
    int t = 1;
    //cin>>t;
    while(t--){
        solve();
    }
}
