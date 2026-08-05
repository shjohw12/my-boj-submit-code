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

    int n, G; cin >> n >> G;

    vector<int> A(n + 5);
    vector<int> psum(n + 5);
    for (int i = 1; i <= n; i++) {
        cin >> A[i];
        psum[i] = psum[i - 1] + A[i];
    }

    vector<int> dp(n + 5);

    for (int i = 1; i <= n; i++) {
        dp[i] = i * psum[i];
    }

    for (int g = 1; g < G; g++) {
        vector<int> dp_nxt(n + 5);

        function<void(int, int, int, int)> solve = [&](int le, int ri, int lo, int hi) {
            if (le > ri) return;
            int mid = (le + ri) / 2;

            int k = lo;

            for (int i = lo + 1; i <= min(mid - 1, hi); i++) {
                if (dp[i] + (psum[mid] - psum[i]) * (mid - i) <
                    dp[k] + (psum[mid] - psum[k]) * (mid - k)) {
                    k = i;
                }
            }

            dp_nxt[mid] = dp[k] + (psum[mid] - psum[k]) * (mid - k);

            solve(le, mid - 1, lo, k);
            solve(mid + 1, ri, k, hi);
        };

        solve(1, n, 1, n);

        swap(dp, dp_nxt);
    }

    cout << dp[n] << '\n';

    return 0;
}