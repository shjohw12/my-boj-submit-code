#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 22;

int n, allsum;
int A[N][N], sum[N][N], dp[N][N][40001];

int f(int x, int y, int val) {
    if (dp[x][y][val] >= 0) return dp[x][y][val];
    if (x == n) return dp[x][y][val] = abs(val*2-allsum);
    int ret = f(x+1, y, val+sum[x+1][y]);
    for (int i=y+1; i<=n; i++) ret = min(ret, f(x+1, i, val+sum[x+1][i]));
    return dp[x][y][val] = ret;
}

int main() {
    scanf("%d", &n);
    for (int i=1; i<=n; i++) {
        for (int j=1; j<=n; j++) {
            int a;
            scanf("%d", &a);
            allsum += A[j][n+1-i] = a;
        }
    }
    for (int i=1; i<=n; i++) {
        for (int j=1; j<=n; j++) sum[i][j] = sum[i][j-1] + A[i][j];
    }
    memset(dp, -1, sizeof(dp));
    int res = 40000, resh;
    for (int i=0; i<=n; i++) {
        int cur = f(1, i, sum[1][i]);
        if (cur < res) {
            res = cur;
            resh = i;
        }
    }
    int oldsum = sum[1][resh];
    printf("%d\n%d ", res, resh);
    for (int i=2; i<=n; i++) {
        for (int j=resh; j<=n; j++) {
            if (dp[i][j][oldsum+sum[i][j]] == res) {
                printf("%d ", j);
                resh = j;
                oldsum += sum[i][j];
                break;
            }
        }
    }
    return 0;
}