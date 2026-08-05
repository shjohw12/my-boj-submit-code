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

        // debug(i, dp[i][1]);

        for (int j = 2; j <= min(i, k); j++) {

            int here = -1;

            for (int le = j - 1, ri = i - 1; le <= ri;) {
                int mid = (le + ri) / 2;

                if (i == 3 && j == 2) {
                    debug(mid, dp[mid][j - 1] - P[i] + P[mid]);
                }

                if (dp[mid][j - 1] - P[i] + P[mid] >= 0) {
                    here = mid;
                    ri = mid - 1;
                }
                else {
                    le = mid + 1;
                }
            }

            if (i == 3 && j == 2) {
                debug(here);
            }


            if (here != -1) {
                dp[i][j] = P[i] - P[here];
            }


            here = -1;

            for (int le = j - 1, ri = i - 1; le <= ri;) {
                int mid = (le + ri) / 2;
                if (dp[mid][j - 1] - P[i] + P[mid] <= 0) {
                    here = mid;
                    le = mid + 1;
                }
                else {
                    ri = mid - 1;
                }
            }

            if (here != -1) {
                dp[i][j] = max(dp[i][j], dp[here][j - 1]);
            }


            debug(i, j, dp[i][j]);
        }



        if (i >= k) {
            res = min(res, P[i] - dp[i][k] * k);
        }
    }


    cout << res << '\n';









    return 0;
}