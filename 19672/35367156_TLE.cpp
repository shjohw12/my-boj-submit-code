#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;



using lll = __int128;

pair<lll, lll> operator+(pair<lll, lll> l, pair<lll, lll> r) {
    return pair<lll, lll>(l.first + r.first, l.second + r.second);
}

signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0);



    int n, k; cin >> n >> k;
    vector<int> A(n + 5);
    for (int i = 1; i <= n; i++) {
        cin >> A[i];
    }

    lll res = 1e30;

    for (int le = 0, ri = 1e17; le <= ri;) {
        lll mid = (le + ri) / 2;

        vector<vector<pair<lll, lll>>> dp(n + 5, vector<pair<lll, lll>>(2));

        dp[0][1] = pair<lll, lll>(-1e30, -1e30);

        for (int i = 1; i <= n; i++) {
            dp[i][0] = max(dp[i - 1][0], dp[i - 1][1]);
            dp[i][1] = max(dp[i - 1][0] + pair<lll, lll>(A[i] - mid, -1), dp[i - 1][1] + pair<lll, lll>(A[i], 0));
        }

        pair<lll, lll> mx = max(dp[n][0], dp[n][1]);

        res = min(res, mid * k + mx.first);

        if (-mx.second >= k) {
            le = mid + 1;
        }
        else {
            ri = mid - 1;
        }
    }


    cout << int(res) << '\n';




    return 0;
}