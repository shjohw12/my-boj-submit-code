#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 1e5+5;

int A[N], dp[N][21][3];
int main() {
    int n,m;
    scanf("%d%d",&n,&m);
    for (int i=1; i<=n; i++) {
        getchar();
        char c = getchar();
        A[i] = (c=='H')?0:(c=='P'?1:2);
    }
    int res = 0;
    for (int i=0; i<3; i++) {
        dp[1][0][i] = (A[i]==((i+2)%3));
        res = max(res, dp[1][0][i]);
    }
    for (int i=2; i<=n; i++) {
        for (int j=0; j<=min(i-1, m); j++) {
            for (int k=0; k<3; k++) {
                dp[i][j][k] = dp[i-1][j][k] + (A[i]==((k+2)%3));
                if (!j) {
                    res = max(res, dp[i][j][k]);
                    continue;
                }
                for (int l=1; l<=2; l++) {
                    dp[i][j][k] = max(dp[i][j][k], dp[i-1][j-1][(k+l)%3] + (A[i]==((k+2)%3)));
                }
                res = max(res, dp[i][j][k]);
            }
        }
    }
    printf("%d\n", res);
    return 0;
}