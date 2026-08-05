#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef unsigned long long ull;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int nmax = 1e3+5;
const int R = 1e4+7;

int dp[nmax][10];
int main() {
    int n;
    scanf("%d", &n);
    for (int i = 0; i < 10; i++) dp[1][i] = 1;
    for (int i = 2; i <= n; i++) {
        for (int j = 0; j < 10; j++) {
            for (int k = 0; k <= j; k++) {
                dp[i][j] = (dp[i][j] + dp[i-1][k]) % R;
            }
        }
    }
    int res = 0;
    for (int i = 0; i < 10; i++) res = (res + dp[n][i]) % R;
    printf("%d", res);
    return 0;
}