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

    int x,y,m; cin>>x>>y>>m;
    vector<int> mon(x),item(y);
    for (auto &i : mon) cin>>i;
    for (auto &i : item) cin>>i;

    int hp = m;

    vector<int> res;

    while (sz(mon) + sz(item)) {
        if (sz(mon) == 0 || ( hp <= m/2 && sz(item) ) ) {
            res.push_back(sz(item));
            hp += item.back();
            item.pop_back();
        }
        else {
            res.push_back(-sz(mon));
            hp -= mon.back();
            mon.pop_back();
            if (hp <= 0) {
                cout<<0<<'\n';
                return 0;
            }
        }
    }

    for (auto i : res) cout<<i<<'\n';

    return 0;
}