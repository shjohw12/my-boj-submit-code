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



    int n, m, k; cin >> n >> m >> k;
    vector<pi> a(k);
    for (auto &[i, j] : a) {
        cin >> i >> j;
    }

    sort(all(a));

    vector<pi> v;

    for (auto [i, j] : a) {
        auto it = lower_bound(all(v), pi(j, i), greater<pi>());
        if (it == v.end()) {
            v.emplace_back(j, i);
        }
        else {
            *it = pi(j, i);
        }
    }

    cout << sz(v) << '\n';






    return 0;
}