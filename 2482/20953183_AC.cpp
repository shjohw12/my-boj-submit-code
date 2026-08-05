#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 1e3+5;
const int R = 1e9+3;

int dp[N][N];
int main() {
    int n,k;
    scanf("%d%d", &n,&k);
    for (int i=1; i<=n; i++) {
        dp[i][0] = 1;
        dp[i][1] = i;
    }
    for (int i=2; i<=n; i++) {
        for (int j=2; j<=i; j++) {
            dp[i][j] = (dp[i-1][j] + dp[i-2][j-1]) % R;
        }
    }
    printf("%d\n", (dp[n-3][k-1] + dp[n-1][k]) % R);
    return 0;
}