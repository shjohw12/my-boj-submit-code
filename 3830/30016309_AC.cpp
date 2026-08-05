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

    int n,m;
    while (1) {
        cin>>n>>m;
        if (n == 0) break;

        vector<int> par(n, -1);
        vector<int> weight(n, 0);

        function<int(int)> Find = [&](int x) {
            if (par[x] == -1) return x;
            int ret = Find(par[x]);
            weight[x] += weight[par[x]];
            return par[x] = ret;
        };

        while (m--) {
            char t; cin>>t;
            if (t == '!') {
                int a,b,w; cin>>a>>b>>w;
                --a, --b;
                int x = Find(a), y = Find(b);
                if (x != y) {
                    par[x] = y;
                    weight[x] = w - weight[a] + weight[b];
                }
            }
            else {
                int a,b; cin>>a>>b;
                --a, --b;
                int x = Find(a), y = Find(b);
                if (x != y) cout<<"UNKNOWN"<<'\n';
                else {
                    cout<<weight[a] - weight[b]<<'\n';
                }
            }
        }


    }
    return 0;
}