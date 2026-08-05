#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;



char A[5050];
int dp[5050][5050];



signed main() {
    ios::sync_with_stdio(0); cin.tie(0);



    int n; cin >> n >> (A + 1);
    memset(dp, 0x3f, sizeof(dp));

    for (int i = 1; i <= n; i++) {
        dp[i][i] = 0;
        if (i < n) {
            dp[i][i + 1] = A[i] != A[i + 1];
        }
    }


    for (int x = 3; x <= n; x++) {
        for (int i = 1; i + x - 1 <= n; i++) {

            dp[i][i + x - 1] = min({ dp[i][i + x - 2] + 1, dp[i + 1][i + x - 1] + 1, dp[i + 1][i + x - 2] + (A[i] == A[i + x - 1] ? 0 : 2) });

        }
    }


    cout << dp[1][n] << '\n';


    return 0;
}