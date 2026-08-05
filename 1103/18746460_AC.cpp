#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define mp make_pair
#define ABS(x) ( ((x) >= 0) ? (x) : (-(x)) )
#define MIN(x, y) ( ((x) < (y)) ? (x) : (y) )
#define MAX(x, y) ( ((x) > (y)) ? (x) : (y) )
#define SWAP(x, y) { \
    int ttmp = x; \
    x = y; \
    y = ttmp; \
}
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
typedef pair <int, ll> pil;
typedef pair <ll, int> pli;

int n, m;
int A[52][52];
int dp[51][51];
bool visited[51][51];

int f(int r, int c) {
    if ((r < 1) || (r > n) || (c < 1) || (c > m) || (!A[r][c])) return 0;
    if (visited[r][c]) {
        printf("-1");
        exit(0);
    }
    visited[r][c] = true;
    if (dp[r][c]) {
        visited[r][c] = false;
        return dp[r][c];
    }
    int v = A[r][c];
    int max = f(r - v, c) + 1;
    int cur = f(r + v, c) + 1;
    if (cur > max) max = cur;
    cur = f(r, c - v) + 1;
    if (cur > max) max = cur;
    cur = f(r, c + v) + 1;
    if (cur > max) max = cur;
    visited[r][c] = false;
    return dp[r][c] = max;
}

int main() {
    scanf("%d %d", &n, &m);
    for (int i = 1; i <= n; i++) {
        getchar();
        for (int j = 1; j <= m; j++) {
            char c = getchar();
            if (c != 'H') A[i][j] = c - '0';
        }
    }
    printf("%d", f(1, 1));
    return 0;
}