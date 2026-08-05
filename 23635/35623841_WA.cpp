#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

#ifdef LOCAL
void debug_out() { cerr << endl; }
template<typename Head, typename... Tail>
void debug_out(Head H, Tail... T) { cerr << " " << H, debug_out(T...); }
#define debug(...) cerr << #__VA_ARGS__ << " =", debug_out(__VA_ARGS__)
#else
#define debug(...) 0xF
#endif






int A[222'222];
int P[222'222];
int dp[222'222][11];



signed main() {
#ifdef LOCAL
    freopen("debug", "w", stderr);
#endif
    ios::sync_with_stdio(0);
    cin.tie(0);




    int k, n; cin >> k >> n;
    for (int i = 1; i <= n; i++) {
        cin >> A[i];
        P[i] = P[i - 1] + A[i];
    }


    int res = inf;

    for (int i = 1; i <= n; i++) {
        dp[i][1] = P[i];
        for (int j = 2; j <= min(i, k); j++) {
            int lo = j - 1, hi = i - 1;
            while (hi - lo > 3) {
                int le = (lo + lo + hi) / 3;
                int ri = (lo + hi + hi) / 3;

                int fle = min(dp[le][j - 1], P[i] - P[le]);
                int fri = min(dp[ri][j - 1], P[i] - P[ri]);

                if (fle < fri) {
                    lo = le;
                }
                else {
                    hi = ri;
                }
            }

            int mx = 0;

            for (int x = lo; x <= hi; x++) {
                mx = max(mx, min(dp[x][j - 1], P[i] - P[x]));
            }

            dp[i][j] = mx;
        }

        if (i >= k) {
            res = min(res, P[i] - dp[i][k] * k);
        }
    }


    cout << res << '\n';









    return 0;
}