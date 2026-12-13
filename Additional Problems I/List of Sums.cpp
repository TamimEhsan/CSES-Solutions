#include<bits/stdc++.h>
using namespace std;
 
void solve() {
    int n, m;
    cin >> n;
    m = n*(n-1)/2;
    int ara[n], sums[m];
    for(int i=0;i<m;i++) cin>>sums[i];
    sort(sums,sums+m);

    for(int k=2;k<m;k++) {
        // checking if sums[i] = ara[1]+ara[2];
        ara[0] = sums[0]+sums[1] - sums[k];
        if( ara[0]%2 == 1 ) continue;
        ara[0]/=2;
        ara[1] = sums[0] - ara[0];
        ara[2] = sums[1] - ara[0];

        auto check = [&]() {
            int it = 3;
            std::priority_queue<int, std::vector<int>, std::greater<int>> pq;
            
            for(int i=2;i<m;i++) {
                if( k == i ) continue;
                if( pq.size() != 0 and pq.top() == sums[i] ) {
                    pq.pop();
                    continue;
                }
                if( it == n ) {
                   return false;
                }
                ara[it] = sums[i]-ara[0];
                for(int j=1;j<it;j++) {
                    pq.push(ara[it]+ara[j]);
                }
                it++;
            }
            return true;
        };

        if(check() == false) continue;
        for(int i=0;i<n;i++) cout<<ara[i]<<" "; 
        return;
    }
}
 
int main() {
    solve();
}

