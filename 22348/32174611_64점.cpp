#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;


const int mod = int(1e9) + 7;
int dp[320][50050];
int pf[320][50050];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    dp[1][0] = dp[1][1] = 1;

    for (int i = 2, k = 1;; i++) {
        if (i * (i + 1) / 2 > 50000) break;
        memcpy(dp[i], dp[i - 1], sizeof(int) * (k + 5));
        for (int j = 0; j <= k; j++) {
            dp[i][i + j] += dp[i - 1][j];
            if (dp[i][i + j] >= mod) dp[i][i + j] -= mod;
        }

        k += i;
    }

    for (int i = 1; i <= 318; i++) {
        pf[i][0] = dp[i][0];
        for (int j = 1; j <= 50000; j++) {
            pf[i][j] = pf[i][j - 1] + dp[i][j];
            if (pf[i][j] >= mod) pf[i][j] -= mod;
        }
    }



    int TC; cin >> TC;
    while (TC--) {
        int a, b; cin >> a >> b;
        if (a > b) swap(a, b);

        int res = 0;

        int ri = a;

        for (int r = 1;; r++) {
            assert(r <= 318);
            int all = r * (r + 1) / 2;

            int le = max(0LL, all - b);

            if (le > ri) break;

            res += pf[r][ri] - (le ? pf[r][le - 1] : 0);

            if (res >= mod) res -= mod;
            if (res < 0) res += mod;
        }

        cout << res << '\n';
    }


    return 0;
}