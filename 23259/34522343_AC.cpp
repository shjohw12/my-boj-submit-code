#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;







signed main() {
    ios::sync_with_stdio(0); cin.tie(0);



    int n; cin >> n;
    vector<int> org(5);
    iota(all(org), 0);

    vector<vector<pi>> v;

    for (int i = 1; i <= n; i++) {
        int e; cin >> e;
        vector<pi> edge(e);
        for (auto &[s, t] : edge) {
            cin >> s >> t;
            --s, --t;
        }
        auto order = org;

        auto mn = edge;

        do {
            vector<pi> cur;
            for (auto [s, t] : edge) {
                if (order[s] > order[t]) {
                    swap(s, t);
                }
                cur.emplace_back(order[s], order[t]);
            }
            sort(all(cur));
            mn = min(mn, cur);
        } while (next_permutation(all(order)));

        v.push_back(mn);
    }

    sort(all(v));

    int res = 0;

    for (auto &u : v) {
        auto it = lower_bound(all(v), u);
        auto jt = prev(upper_bound(all(v), u));
        if (it == jt) {
            ++res;
        }
    }

    cout << res << '\n';






    return 0;
}