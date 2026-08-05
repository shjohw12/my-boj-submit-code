#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;




using ti = tuple<int, int, int>;



signed main() {
    ios::sync_with_stdio(0); cin.tie(0);



    int n, m; cin >> n >> m;

    vector<int> zip;

    vector<int> b(n);
    for (auto &i : b) {
        cin >> i;
        zip.push_back(i);
    }

    vector<ti> a(m);
    for (auto &[r, l, cost] : a) {
        cin >> l >> r >> cost;
        zip.push_back(l);
        zip.push_back(r);
    }

    sort(all(zip));
    zip.erase(unique(all(zip)), zip.end());

    for (auto &i : b) {
        i = lower_bound(all(zip), i) - zip.begin();
    }

    for (auto &[r, l, cost] : a) {
        l = lower_bound(all(zip), l) - zip.begin();
        r = lower_bound(all(zip), r) - zip.begin();
    }


    sort(all(a));
    sort(all(b));

    vector<int> dp(m, inf);

    for (int i = 0; i < m; i++) {
        auto &[r, l, cost] = a[i];

        if (l <= b[0]) {
            dp[i] = cost;
        }
        else {
            int y = lower_bound(all(b), l) - b.begin() - 1;

            for (int j = 0; j < i; j++) {
                auto &[pr, pl, pcost] = a[j];

                int x = upper_bound(all(b), pr) - b.begin();

                if (x <= y) {
                    continue;
                }

                if (x - 1 < y + 1) {
                    dp[i] = min(dp[i], max(dp[j], cost));
                }
                else {
                    dp[i] = min(dp[i], max(dp[j], cost + pcost));
                }
            }
        }

        // cout << endl;
        // cout << l << ' ' << r << ' ' << dp[i] << endl;
        // cout << endl;

    }

    int res = inf;

    for (int i = 0; i < m; i++) {
        auto &[r, l, cost] = a[i];
        if (r >= b.back()) {
            res = min(res, dp[i]);
        }
    }

    if (res == inf) {
        res = -1;
    }

    cout << res << '\n';


    return 0;
}