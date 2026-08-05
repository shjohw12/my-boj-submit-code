#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
#define x first
#define y second
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;



signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n,en,st; cin>>n>>st>>en;
    using ti = tuple<int,int,int>;

    vector<ti> input(n);
    for (auto &[a,b,c] : input) cin>>a>>b>>c;
    sort(all(input));

    set<ti> se;
    se.insert(ti(st, 0, 0));

    for (auto &[x,lo,hi] : input) {

        auto it = se.lower_bound(ti(lo+1, minf, minf));
        vector<int> up,down;

        while (it != se.end()) {
            auto [y,X,d] = *it;
            if (y >= hi) break;
            else {
                up.push_back(d + x - X + abs(hi - y));
                down.push_back(d + x - X + abs(lo - y));
                it = se.erase(it);
            }
        }

        sort(all(up));
        sort(all(down));

        if (sz(up)) {
            se.insert(ti(hi, x, up[0]));
        }
        if (sz(down)) {
            se.insert(ti(lo, x, down[0]));
        }
    }

    set<int> res;
    int dist = inf;
    for (auto &[y,x,d] : se) {

        if (d + en - x > dist) continue;

        if (d + en - x < dist) {
            dist = d + en - x;
            res.clear();
            res.insert(y);
        }
        else {
            res.insert(y);
        }
    }

    cout<<dist<<'\n';
    cout<<sz(res)<<' ';
    for (auto &i : res) cout<<i<<' ';
    cout<<'\n';

    return 0;
}