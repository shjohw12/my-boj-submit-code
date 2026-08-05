#include <stdio.h>
using namespace std;

int s, m, n;
int A[1000][1000];
int B[1000][1000];
int dp[2000001];
int main()
{
    scanf("%d %d %d", &s, &m, &n);
    for (int i = 0; i < m; i++) {
        int p;
        scanf(" %d", &p);
        A[i][i] = p;
        for (int j = 0; j < i; j++) A[j][i] = A[j][i-1] + p;
        for (int j = 0; j < i; j++) A[i+1][j] = A[i][j] - p;
    }
    int all = A[0][m-1];
    for (int i = 1; i < m; i++) {
        for (int j = 0; j < i; j++) A[i][j] += all;
    }
    for (int i = 0; i < n; i++) {
        int p;
        scanf(" %d", &p);
        B[i][i] = p;
        for (int j = 0; j < i; j++) B[j][i] = B[j][i-1] + p;
        for (int j = 0; j < i; j++) B[i+1][j] = B[i][j] - p;
    }
    all = B[0][n-1];
    for (int i = 1; i < n; i++) {
        for (int j = 0; j < i; j++) B[i][j] += all;
    }
    int res = 0;
    for (int i = 0; i < m; i++) {
        for (int j = i; j < i + m; j++) {
            int asum = A[i][j % m];
            if (asum >= s) {
                if (asum == s) res++;
                break;
            }
            if (dp[asum]) {
                res += dp[asum];
                continue;
            }
            int cnt = 0;
            for (int k = 0; k < n; k++) {
                for (int l = k; l < k + n; l++) {
                    int bsum = B[k][l % n];
                    if (asum + bsum >= s) {
                        if (asum + bsum == s) cnt++;
                        break;
                    }
                }
            }
            res += cnt;
            dp[asum] = cnt;
        }
    }
    printf("%d", res);
    return 0;
}