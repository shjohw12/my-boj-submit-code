#include <bits/stdc++.h>
using namespace std;
const int Size = 1e5+1;
const int INF = 16e6+1;

int n;
int dp[16][Size];
int W[16][16];
int allvisit = 1;

int tsp(int cur, int visit, int sum) {
    if (visit == allvisit) return sum + W[cur][0];
    if (dp[cur][visit] > 0) return sum + dp[cur][visit];
    int min = INF;
    for (int i = 0; i < n; i++) {
        if (!(visit & (1 << i))) {
            int tmp = tsp(i, visit | (1 << i), sum + W[cur][i]);
            if (tmp < min) min = tmp;
        }
    }
    return (dp[cur][visit] = min - sum) + sum;
}

int main() {
    scanf("%d", &n);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            int w;
            scanf(" %d", &w);
            if (w == 0) W[i][j] = INF;
            else W[i][j] = w;
        }
    }
    for (int i = 1; i < n; i++) allvisit |= (1 << i);
    printf("%d", tsp(0, 1, 0));
    return 0;
}