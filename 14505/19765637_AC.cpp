#include <bits/stdc++.h>
using namespace std;
const int nsize = 1e3+5;
const int R = 2e9+7;

char str[nsize];
int dp[nsize][nsize];

int f(int l, int r) {
    if (l > r) return 0;
    if (dp[l][r] >= 0) return dp[l][r];
    if (str[l] == str[r]) {
        if (r - l == 1) return dp[l][r] = 3;
        return dp[l][r] = ((f(l, r-1) + f(l+1, r)) % R + 1) % R;
    }
    return dp[l][r] = ((f(l, r-1) + f(l+1, r)) % R - f(l+1, r-1)) % R;
}


int main() {
    scanf("%s", str);
    int n = strlen(str);
    memset(dp, -1, sizeof(dp));
    for (int i = 0; i < n; i++) dp[i][i] = 1;
    printf("%d", f(0, n-1));
    return 0;
}