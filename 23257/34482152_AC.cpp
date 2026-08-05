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

    vector<vector<bool>> dp(m + 1, vector<bool>(1 << 10));
    dp[0][0] = true;

    for (int x = 0; x < n; x++) {
        int a; cin >> a;
        a = abs(a);
        auto dp_nxt = dp;

        for (int i = 0; i < m; i++) {
            for (int j = 0; j < 1024; j++) {
                if (dp[i][j] == false) {
                    continue;
                }
                for (int k = i + 1, jj = j ^ a; k <= m; k++, jj ^= a) {
                    dp_nxt[k][jj] = true;
                }
            }
        }

        swap(dp, dp_nxt);
    }

    int res = 0;

    for (int i = 1023; i >= 1; i--) {
        if (dp[m][i]) {
            res = i;
            break;
        }
    }

    cout << res << '\n';





    return 0;
}