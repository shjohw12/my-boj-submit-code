#include <bits/stdc++.h>
#define pb push_back
#define fi first
#define se second
using namespace std;
using ll = long long;
using pii = pair <int, int>;
using pll = pair <ll, ll>;

const int inf = 1e9;

queue <pii> q;

int main() {
    int n,m,a,b,x,y, line[505], dp[105][505], inq[105][505];
    scanf("%d%d%d%d%d%d", &n,&m,&a,&b,&x,&y);
    for (int i=0; i<m; i++) scanf("%d", line+i);
    line[m] = -1;
    for (int i=1; i<=n; i++) {
        for (int j=0; j<=m; j++) dp[i][j] = inf;
    }
    q.push({a, 0});
    dp[a][0] = 0;
    while (q.size()) {
        pii cur = q.front(); q.pop();
        int i = cur.fi, j = cur.se;
        inq[i][j] = 0;
        if (i == b && j == m) continue;
        // right
        if (i < n) {
            if (dp[i+1][j] > dp[i][j] + y) {
                dp[i+1][j] = dp[i][j] + y;
                if (!inq[i+1][j]) {
                    q.push({i+1, j});
                    inq[i+1][j] = 1;
                }
            }
            if (line[j] == i) {
                if (dp[i+1][j+1] > dp[i][j]) {
                    dp[i+1][j+1] = dp[i][j];
                    if (!inq[i+1][j+1]) {
                        q.push({i+1, j+1});
                        inq[i+1][j+1] = 1;
                    }
                }
            }
        }
        // left
        if (i > 1) {
            if (dp[i-1][j] > dp[i][j] + y) {
                dp[i-1][j] = dp[i][j] + y;
                if (!inq[i-1][j]) {
                    q.push({i-1, j});
                    inq[i-1][j] = 1;
                }
            }
            if (line[j] == i-1) {
                if (dp[i-1][j+1] > dp[i][j]) {
                    dp[i-1][j+1] = dp[i][j];
                    if (!inq[i-1][j+1]) {
                        q.push({i-1, j+1});
                        inq[i-1][j+1] = 1;
                    }
                }
            }
        }
        // down
        if (j < m) {
            if (dp[i][j+1] > dp[i][j] + (line[j] == i || line[j] == i-1 ? x : 0)) {
                dp[i][j+1] = dp[i][j] + (line[j] == i || line[j] == i-1 ? x : 0);
                if (!inq[i][j+1]) {
                    q.push({i, j+1});
                    inq[i][j+1] = 1;
                }
            }
        }
    }
    printf("%d\n", dp[b][m]);
    return 0;
}