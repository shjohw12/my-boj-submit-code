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




    int n, L; cin >> n >> L;
    vector<pi> a(n);
    vector<pi> line;
    for (auto &[i, j] : a) {
        cin >> i >> j;
        if (i > j) {
            swap(i, j);
        }
        if (j - i > L / 2) {
            i += L;
            swap(i, j);
        }
        line.push_back(pi(i, j));
        line.push_back(pi(i + L, j + L));
    }

    sort(all(line));

    vector<pi> mn(2 * n);
    mn[2 * n - 1] = pi(2 * n - 1, line[2 * n - 1].second);

    for (int i = 2 * n - 2; i >= 0; i--) {
        if (line[i].second < mn[i + 1].second) {
            mn[i] = pi(i, line[i].second);
        }
        else {
            mn[i] = mn[i + 1];
        }
    }

    vector<vector<pi>> dp(20, vector<pi>(n));

    for (int i = 0; i < n; i++) {
        int ri = line[i].second;
        int idx = lower_bound(all(line), pi(ri, inf)) - line.begin();

        auto [x, y] = mn[idx];

        dp[0][i] = pi(x % n, y - ri);
    }

    for (int i = 1; i < 20; i++) {
        for (int j = 0; j < n; j++) {

            auto [jj, b] = dp[i - 1][j];
            auto [c, d] = dp[i - 1][jj];

            dp[i][j] = pi(c, b + d);
        }
    }

    int res = inf;

    for (int i = 0; i < n; i++) {
        int cnt = 0;

        int idx = i, sum = 0;
        for (int j = 19; j >= 0; j--) {
            if (sum + dp[j][idx].second < L) {
                sum += dp[j][idx].second;
                idx = dp[j][idx].first;
                cnt |= 1LL << j;
            }
        }

        res = min(res, cnt + 1);
    }

    cout << res << '\n';









    return 0;
}