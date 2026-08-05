#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 1e5+5;

char str[N];
int dp[N][7];
int main() {
    scanf("%s", str+1);
    int n = strlen(str+1);
    memset(dp, -1, sizeof(dp));
    dp[1][1] = (str[1] != 'B');
    for (int i=2; i<=n; i++) {
        if (dp[i-1][6] < 0) dp[i][1] = dp[i-1][1] + (str[i] != 'B');
        else dp[i][1] = min(dp[i-1][1], dp[i-1][6]) + (str[i] != 'B');
        if (dp[i-1][1] >= 0) dp[i][2] = dp[i-1][1] + (str[i] != 'A');
        if (dp[i-1][2] >= 0) dp[i][3] = dp[i-1][2] + (str[i] != 'N');
        if (dp[i-1][3] >= 0) dp[i][4] = dp[i-1][3] + (str[i] != 'A');
        if (dp[i-1][4] >= 0) {
            if (dp[i-1][6] >= 0) dp[i][5] = min(dp[i-1][4], dp[i-1][6]) + (str[i] != 'N');
            else dp[i][5] = dp[i-1][4] + (str[i] != 'N');
        }
        if (dp[i-1][5] >= 0) dp[i][6] = dp[i-1][5] + (str[i] != 'A');
    }
    printf("%d\n", dp[n][6]);
    return 0;
}