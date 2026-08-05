#include<bits/stdc++.h>
#define int long long
#define sz(x) (int)(x).size()
#define all(x) (x).begin(),(x).end()
#define pb push_back
#define x first
#define y second
using namespace std;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

char A[105];
// [모음][자음][L]
int dp[105][3][3][2];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    cin>>(A+1);
    int n = strlen(A+1);
    dp[0][0][0][0] = 1;
    for (int i=1; i<=n; i++) {
        if (A[i] == '_') {
            // 모음
            for (int j=1; j<3; j++) {
                dp[i][j][0][0] += (dp[i-1][j-1][0][0] + dp[i-1][j-1][1][0] + dp[i-1][j-1][2][0])*5;
                dp[i][j][0][1] += (dp[i-1][j-1][0][1] + dp[i-1][j-1][1][1] + dp[i-1][j-1][2][1])*5;
            }
            // L이 아닌 자음
            for (int j=1; j<3; j++) {
                dp[i][0][j][0] += (dp[i-1][0][j-1][0] + dp[i-1][1][j-1][0] + dp[i-1][2][j-1][0])*20;
                dp[i][0][j][1] += (dp[i-1][0][j-1][1] + dp[i-1][1][j-1][1] + dp[i-1][2][j-1][1])*20;
            }
            // L
            for (int j=1; j<3; j++) {
                dp[i][0][j][1] += dp[i-1][0][j-1][0] + dp[i-1][1][j-1][0] + dp[i-1][2][j-1][0] +
                dp[i-1][0][j-1][1] + dp[i-1][1][j-1][1] + dp[i-1][2][j-1][1];
            }
        }
        else if (A[i] == 'A' || A[i] == 'E' || A[i] == 'I' || A[i] == 'O' || A[i] == 'U') {
            for (int j=1; j<3; j++) {
                dp[i][j][0][0] += (dp[i-1][j-1][0][0] + dp[i-1][j-1][1][0] + dp[i-1][j-1][2][0]);
                dp[i][j][0][1] += (dp[i-1][j-1][0][1] + dp[i-1][j-1][1][1] + dp[i-1][j-1][2][1]);
            }
        }
        else if (A[i] == 'L') {
            for (int j=1; j<3; j++) {
                dp[i][0][j][1] += dp[i-1][0][j-1][0] + dp[i-1][1][j-1][0] + dp[i-1][2][j-1][0] +
                dp[i-1][0][j-1][1] + dp[i-1][1][j-1][1] + dp[i-1][2][j-1][1];
            }
        }
        else {
            for (int j=1; j<3; j++) {
                dp[i][0][j][0] += (dp[i-1][0][j-1][0] + dp[i-1][1][j-1][0] + dp[i-1][2][j-1][0]);
                dp[i][0][j][1] += (dp[i-1][0][j-1][1] + dp[i-1][1][j-1][1] + dp[i-1][2][j-1][1]);
            }
        }
    }
    int res = 0;
    for (int i=0; i<3; i++) {
        for (int j=0; j<3; j++) {
            res += dp[n][i][j][1];
        }
    }
    cout<<res<<'\n';
    return 0;
}