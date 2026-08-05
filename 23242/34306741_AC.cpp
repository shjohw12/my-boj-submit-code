#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;


using ld = long double;
#define double ld


int A[4040];
double dp[4040][35];



signed main() {
    ios::sync_with_stdio(0); cin.tie(0);



    int B, n; cin >> B >> n;


    for (int i = 1; i <= n; i++) {
        cin >> A[i];
    }

    fill(&dp[0][0], &dp[0][0] + 4040 * 35, 1e18);

    dp[0][0] = dp[1][1] = 0;

    for (int i = 2; i <= n; i++) {

        int sum = 0, sqsum = 0;

        for (int j = i; j >= 1; j--) {
            sum += A[j];
            sqsum += A[j] * A[j];

            double avg = sum / double(i - j + 1);

            for (int k = 1; k <= min(i, B); k++) {
                dp[i][k] = min(dp[i][k], dp[j - 1][k - 1] + sqsum + avg * avg * (i - j + 1) - 2 * avg * sum);
            }
        }
    }

    double res = 1e18;

    for (int i = 1; i <= B; i++) {
        res = min(res, dp[n][i]);
    }

    cout << fixed << setprecision(20);
    cout << res << '\n';






    return 0;
}