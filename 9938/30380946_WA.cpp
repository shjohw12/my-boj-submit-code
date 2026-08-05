#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;





signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n,m; cin>>n>>m;
    vector<int> par(m);
    iota(all(par), 0);
    vector<bool> chk(m);

    function<int(int)> Find = [&](int x) {
        return par[x] == x ? x : par[x] = Find(par[x]);
    };

    while (n--) {
        int a,b; cin>>a>>b;
        --a, --b;
        a = Find(a), b = Find(b);
        if (!chk[a]) {
            cout<<"LADICA"<<'\n';
            par[a] = b;
        }
        else if (!chk[b]) {
            cout<<"LADICA"<<'\n';
            par[a] = b;
            chk[b] = 1;
        }
        else {
            cout<<"SMECE"<<'\n';
        }
    }


    return 0;
}