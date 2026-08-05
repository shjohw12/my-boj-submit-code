#include <stdio.h>
#include <memory.h>
using namespace std;

int memo[1001][1001];
int cur[1001];
int tmp[1001];
int main()
{
    int n, m;
    scanf("%d %d", &n, &m);

    for (int i = 1; i <= m; i++) {
        int t;
        scanf(" %d", &t);
        cur[i] = cur[i-1] + t;
    }

    for (int i = 2; i < n; i++) {
        for (int j = 1; j <= m; j++) {
            int t;
            scanf(" %d", &t);
            for (int k = 1; k <= j; k++) {
                memo[k][j+1-k] = memo[k][j-k] + t;
            }
        }
        for (int j = 1; j <= m; j++) {
            int max = cur[j] + memo[j][1];
            for (int k = 1; k < j; k++) {
                int t = cur[k] + memo[k][j-k+1];
                if (t > max) max = t;
            }
            for (int k = j + 1; k <= m; k++) {
                int t = cur[k] + memo[j][k-j+1];
                if (t > max) max = t;
            }
            tmp[j] = max;
        }
        memcpy(cur+1, tmp+1, sizeof(int)*m);
    }
    for (int i = 1; i <= m; i++) {
        int t;
        scanf(" %d", &t);
        for (int j = 1; j <= i; j++) {
            memo[j][i+1-j] = memo[j][i-j] + t;
        }
    }
    int res = cur[1] + memo[1][m];
    for (int i = 2; i <= m; i++) {
        int v = cur[i] + memo[i][m-i+1];
        if (v > res) res = v;
    }

    printf("%d", res);
    return 0;
}