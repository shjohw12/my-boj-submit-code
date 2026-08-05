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

    vector<int> A(n);
    for (auto &i : A) cin >> i;

    const int mod = int(1e9) + 7;

    vector<int> dp(n);
    dp[0] = 1;
    int mx = A[0];
    int all = 2;

    for (int i = 1; i < n; i++) {
        if (A[i] < mx) {
            dp[i] = dp[i - 1];
        }
        else {
            dp[i] = all;
            mx = A[i];
        }
        all += dp[i];
        if (all >= mod) all -= mod;
    }

    cout << dp[n - 1] << '\n';

    return 0;
}