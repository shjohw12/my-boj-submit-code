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
    int t; cin >> t;
    vector<pi> A;
    while (t--) {
        int a, b; cin >> a >> b;
        if (a < 0 || a > n || b < 0 || b > m) {
            continue;
        }
        A.push_back(pi(a, b));
    }

    sort(all(A));

    vector<pi> v;

    for (auto [j, i] : A) {
        auto it = lower_bound(all(v), pi(i, j));

        if (it == v.end()) {
            v.emplace_back(i, j);
        }
        else {
            *it = pi(i, j);
        }
    }


    cout << sz(v) << '\n';






    return 0;
}