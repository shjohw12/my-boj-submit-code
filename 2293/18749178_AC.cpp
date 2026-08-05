#include <bits/stdc++.h>
using namespace std;

int A[100];
int dp[10001];
int tmp[10001];

int main() {
    int n, k;
    scanf("%d %d", &n, &k);
    for (int i = 0; i < n; i++) scanf(" %d", A+i);
    dp[0] = 1;
    for (int i = 0; i < n; i++) {
        int cur = A[i];
        memset(tmp, 0, sizeof(tmp));
        for (int j = cur; j <= k; j += cur) {
            for (int m = 0; j + m <= k; m++) {
                tmp[j + m] += dp[m];
            }
        }
        for (int j = cur; j <= k; j++) dp[j] += tmp[j];
    }
    printf("%d", dp[k]);
    return 0;
}