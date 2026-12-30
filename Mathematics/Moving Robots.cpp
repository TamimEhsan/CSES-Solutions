#include "bits/stdc++.h"
using namespace std;

int N = 8;
int SZ = 64;

vector<int> get_next(int p) {
    vector<int> nxt;
    if( p%N != 0 ) nxt.push_back(p-1);
    if( p%N != N-1 ) nxt.push_back(p+1);
    if( p/N != 0 ) nxt.push_back(p-N);
    if( p/N != N-1 ) nxt.push_back(p+N);
    return nxt;
}

int main() {
    int k;
    cin>>k;
    long double pos_prob[SZ][k+1], empty_prob[SZ];
    fill(empty_prob, empty_prob + SZ, 1.0);
    for(int robot = 0;robot<SZ;robot++) {
        memset(pos_prob,0,sizeof(pos_prob));
        pos_prob[robot][0] = 1.0;
        for(int step = 0;step<k;step++) {
            for(int sq=0;sq<SZ;sq++) {
                auto nxt = get_next(sq);
                for(auto nx:nxt)
                    pos_prob[nx][step+1] += pos_prob[sq][step]/nxt.size();
            }
        }
        for(int i=0;i<SZ;i++) empty_prob[i] *= (1-pos_prob[i][k]);
    }
    long double result = 0;
    for(int i=0;i<SZ;i++) result+=empty_prob[i];
    cout<<fixed<<setprecision(6)<<result;
}