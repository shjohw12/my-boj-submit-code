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




    int n, m; cin >> n >> m;
    using ti = tuple<int, int, int>;

    vector<ti> v(n + m);

    for (int i = 0; i < n; i++) {
        auto &[x, y, z] = v[i];
        cin >> x >> y;
        y = -y;
        z = 0;
    }

    for (int i = n; i < n + m; i++) {
        auto &[x, y, z] = v[i];
        cin >> x >> y;
        y = -y;
        z = 1;
    }

    sort(all(v), greater<ti>());

    multiset<int,greater<int>> se;

    int res = 0;

    for (auto [_, y, z] : v) {
        y = -y;
        if (z == 1) {
            se.insert(y);
        }
        else {
            auto it = se.lower_bound(y);
            if (it != se.end()) {
                ++res;
                se.erase(it);
            }
        }
    }

    cout << res << '\n';


    return 0;
}