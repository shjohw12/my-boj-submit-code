#include<bits/stdc++.h>
// #define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;



signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n; cin>>n;
    using P = pair<int,pi>;

    vector<P> v(n);
    for (auto &[y,i] : v) {
        cin>>i.first>>y>>i.second;
    }

    sort(all(v));

    set<pi> se;

    int res = 0;

    for (auto &[_,i] : v) {
        bool ok = 1;

        int le = -(i.first + 1) * i.second;
        int ri = le + i.second;

        auto it = se.lower_bound(pi(le, inf));

        if (it != se.begin() && prev(it)->first <= le && prev(it)->second >= ri) {
            ok = 0;
        }

        it = se.lower_bound(pi(le, minf));

        while (it != se.end()) {
            if (it->first <= ri) {
                ri = max(ri, it->second);
                it = se.erase(it);
            }
            else break;
        }

        while (it != se.begin()) {
            --it;
            if (it->second >= le) {
                le = min(le, it->first);
                ri = max(ri, it->second);
                it = se.erase(it);
            }
            else break;
        }

        if (ok) ++res;

        se.insert(pi(le, ri));
    }

    cout<<res<<'\n';

    return 0;
}