#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int nmax = 1e3+5;

char s1[nmax], s2[nmax];
int dp[nmax][nmax];
int main() {
    scanf("%s\n%s", s1+1, s2+1);
    int l1 = strlen(s1+1), l2 = strlen(s2+1);
    for (int i = 0; i <= l1; i++) dp[0][i] = i;
    for (int i = 0; i <= l2; i++) dp[i][0] = i;
    for (int i = 1; i <= l2; i++) {
        for (int j = 1; j <= l1; j++) {
            if (s2[i] == s1[j]) dp[i][j] = dp[i-1][j-1];
            else {
                dp[i][j] = min(dp[i-1][j-1], min(dp[i][j-1], dp[i-1][j])) + 1;
            }
        }
    }
    printf("%d", dp[l2][l1]);
    return 0;
}