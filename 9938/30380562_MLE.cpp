#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

int par[300300];
int able[300300];

int Find(int x) {
    return par[x] == -1 ? x : par[x] = Find(par[x]);
}


signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n,m; cin>>n>>m;

    memset(par, -1, sizeof(par));
    iota(able, able+m+5, 0);

    // vector<int> par(m, -1);
    // vector<int> able(m);
    // iota(all(able), 0);

    // function<int(int)> Find = [&](int x) {
    //     return par[x] == -1 ? x : par[x] = Find(par[x]);
    // };

    while (n--) {
        int a,b; cin>>a>>b;
        --a, --b;
        a = Find(a), b = Find(b);
        if (able[a] != -1) {
            cout<<"LADICA"<<'\n';
            par[a] = b;
        }
        else if (able[b] != -1) {
            cout<<"LADICA"<<'\n';
            par[a] = b;
            able[b] = -1;
        }
        else {
            cout<<"SMECE"<<'\n';
        }
    }


    return 0;
}