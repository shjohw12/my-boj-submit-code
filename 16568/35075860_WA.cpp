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


    int n, a, b; cin >> n >> a >> b;
    vector<int> dp(n + 5, inf);
    dp[n] = 0;

    for (int i = n; i >= 1; i--) {
        dp[i - 1] = min(dp[i - 1], dp[i] + 1);
        if (i == a) {
            dp[i - a] = min(dp[i - a], dp[i] + 1);
        }
        if (i == b) {
            dp[i - b] = min(dp[i - b], dp[i] + 1);
        }
        if (i > a) {
            dp[i - a - 1] = min(dp[i - a - 1], dp[i] + 1);
        }
        if (i > b) {
            dp[i - b - 1] = min(dp[i - b - 1], dp[i] + 1);
        }
    }

    cout << dp[0] << '\n';






    return 0;
}