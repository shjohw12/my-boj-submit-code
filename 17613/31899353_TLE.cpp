#include<bits/stdc++.h>
// #define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;


char dp[21005][21005];

int solve(int x, int y) {
    if (x > y) return 0;

    if (x <= 21000 && y <= 21000) {
        if (~dp[x][y]) return dp[x][y];
    }

    int ret = 1;

    for (int i = __lg(x), j = (1LL << i) - 1;; i++, j = 2 * j + 1) {
        if (j > y) break;
        if (x < 2 * j + 1) {
            ret = max(ret, i + solve(max(x - j, int(1)), min(y - j, j)));
        }
    }

    if (x <= 21000 && y <= 21000) dp[x][y] = ret;

    return ret;
}


signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    memset(dp, -1, sizeof(dp));

    int TC; cin >> TC;
    while (TC--) {
        int x, y; cin >> x >> y;
        cout << solve(x, y) << '\n';
    }

    return 0;
}