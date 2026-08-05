#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 1e6+5;

char str[505];
int dp[505][505];
int main() {
    scanf("%s", str+1);
    int n = strlen(str+1);
    for (int i=1; i<n; i++) {
        if (str[i] == 'g' && str[i+1] == 'c') {
            dp[i][i+1] = 2;
        }
        if (str[i] == 'a' && str[i+1] == 't') {
            dp[i][i+1] = 2;
        }
    }
    for (int i=3; i<=n; i++) {
        for (int j=1; j<=n-i+1; j++) {
            if (str[j] == 'g' && str[j+i-1] == 'c') {
                dp[j][j+i-1] = dp[j+1][j+i-2] + 2;
            }
            if (str[j] == 'a' && str[j+i-1] == 't') {
                dp[j][j+i-1] = dp[j+1][j+i-2] + 2;
            }
            for (int k=1; k<i; k++) {
                dp[j][j+i-1] = max(dp[j][j+i-1], dp[j][j+k-1] + dp[j+k][j+i-1]);
            }
        }
    }
    printf("%d\n", dp[1][n]);
    return 0;
}