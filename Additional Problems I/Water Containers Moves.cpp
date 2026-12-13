#include<bits/stdc++.h>
using namespace std;

struct Node {
    int x, y, m;
    string move;
};

const int N = 1001;
Node vis[N][N];

void print(int ux, int uy, int tot, int move) {

    if( ux == 0 and uy == 0 ) {
        cout<<move<<" "<<tot<<endl;
        return;
    }

    print(vis[ux][uy].x,vis[ux][uy].y,tot,move+1);
    cout<<vis[ux][uy].move<<endl;
}
void solve() {
    int a, b, t;
    cin >> a >> b >> t;
    if( t% __gcd(a,b) != 0 ) {
        cout<<-1;return;
    }
    vis[0][0] = {0,0,1,""};
    set<pair<int,pair<int,int>>> q;
    q.insert({0,{0,0}});
    int cnt = 0;
    int ux,uy;
    while(q.size()) {
        auto u = *q.begin(); q.erase(q.begin());
         ux = u.second.first;  uy = u.second.second;
        
        int um = vis[ux][uy].m;
        // cout<< ux <<" "<<uy<<" "<<um<<endl; 
        if(ux == t) break;
        // if(cnt++ > 10) break;
        int vx,vy,vm;
        // fill x
        vx = a; vy = uy; vm = abs(vx-ux) + abs(vy-uy);
        if( vis[vx][vy].m == 0 or vis[vx][vy].m > um+vm ) {
            q.erase({vis[vx][vy].m,{vis[vx][vy].x,vis[vx][vy].y}});
            vis[vx][vy] = {ux,uy,um+vm,"FILL A"};
            q.insert({um+vm,{vx,vy}});
        }
        // fill y
        vx = ux; vy = b; vm = abs(vx-ux) + abs(vy-uy);
        if( vis[vx][vy].m == 0 or vis[vx][vy].m > um+vm ) {
            q.erase({vis[vx][vy].m,{vis[vx][vy].x,vis[vx][vy].y}});
            vis[vx][vy] = {ux,uy,um+vm,"FILL B"};
            q.insert({um+vm,{vx,vy}});
        }
        // empty x
        vx = 0; vy = uy; vm = abs(vx-ux) + abs(vy-uy);
        if( vis[vx][vy].m == 0 or vis[vx][vy].m > um+vm ) {
            q.erase({vis[vx][vy].m,{vis[vx][vy].x,vis[vx][vy].y}});
            vis[vx][vy] = {ux,uy,um+vm,"EMPTY A"};
            q.insert({um+vm,{vx,vy}});
        }
        // empty y
        vx = ux; vy = 0; vm = abs(vx-ux) + abs(vy-uy);
        if( vis[vx][vy].m == 0 or vis[vx][vy].m > um+vm ) {
            q.erase({vis[vx][vy].m,{vis[vx][vy].x,vis[vx][vy].y}});
            vis[vx][vy] = {ux,uy,um+vm,"EMPTY B"};
            q.insert({um+vm,{vx,vy}});
        }
        // move x -> y
        vm = min(b-uy, ux);
        vx = ux-vm; vy = uy+vm;
        if( vis[vx][vy].m == 0 or vis[vx][vy].m > um+vm ) {
            q.erase({vis[vx][vy].m,{vis[vx][vy].x,vis[vx][vy].y}});
            vis[vx][vy] = {ux,uy,um+vm,"MOVE A B"};
            q.insert({um+vm,{vx,vy}});
        }
        // move y -> x
        vm = min(a-ux, uy);
        vx = ux+vm; vy = uy-vm;
        if( vis[vx][vy].m == 0 or vis[vx][vy].m > um+vm ) {
            q.erase({vis[vx][vy].m,{vis[vx][vy].x,vis[vx][vy].y}});
            vis[vx][vy] = {ux,uy,um+vm,"MOVE B A"};
            q.insert({um+vm,{vx,vy}});
        }
    }
    if( vis[t][uy].m == 0 ) {
        cout<<-1; return;
    }
    
    print(t,uy,vis[t][uy].m-1,0);

}
 
int main() {
    solve();
}

