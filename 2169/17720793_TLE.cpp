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
    if (n == 1) {
        printf("%d", cur[m]);
        return 0;
    }
    for (int i = 2; i < n; i++) {
        for (int j = 1; j <= m; j++) {
            int t;
            scanf(" %d", &t);
            memo[j][1] = t;
            tmp[j] = cur[j] + t;
            for (int k = 1; k < j; k++) {
                int v = memo[k][j+1-k] = memo[k][j-k] + t;
                if (cur[k] + v > tmp[j]) tmp[j] = cur[k] + v;
                if (cur[j] + v > tmp[k]) tmp[k] = cur[j] + v;
            }
        }
        memcpy(cur+1, tmp+1, sizeof(int)*m);
    }
    for (int i = 1; i <= m; i++) {
        int t;
        scanf(" %d", &t);
        memo[i][1] = t;
        for (int j = 1; j < i; j++) {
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