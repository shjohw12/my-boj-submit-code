#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;


const int dx[] = { 1,2,2,1,-1,-2,-2,-1 };
const int dy[] = { 2,1,-1,-2,-2,-1,1,2 };




signed main() {
    ios::sync_with_stdio(0); cin.tie(0);



    int n, x, y, k; cin >> n >> x >> y >> k;

    --x, --y;

    vector<vector<double>> dp(n, vector<double>(n));
    dp[x][y] = 1;

    while (k--) {
        vector<vector<double>> dp_nxt(n, vector<double>(n));

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                for (int d = 0; d < 8; d++) {
                    int nx = i + dx[d], ny = j + dy[d];
                    if (nx >= 0 && nx < n && ny >= 0 && ny < n) {
                        dp_nxt[nx][ny] += dp[i][j] / 8.;
                    }
                }
            }
        }

        swap(dp, dp_nxt);
    }

    double res = 0;
    for (int i = 0; i < n; i++) {
        res += accumulate(all(dp[i]), 0.);
    }

    cout << fixed << setprecision(20) << res << '\n';





    return 0;
}