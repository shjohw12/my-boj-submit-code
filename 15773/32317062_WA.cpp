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
    vector<pi> v(n);
    for (auto &i : v) cin >> i.first >> i.second;
    sort(all(v), [](pi l, pi r) {
        int L = l.first + l.second;
        int R = r.first + r.second;
        return L != R ? L < R : l.second < r.second;
    });

    int res = 0;
    int h = 0;

    for (auto [l, d] : v) {
        if (h <= l) {
            h += d;
            ++res;
        }
    }

    cout << res << '\n';

    return 0;
}