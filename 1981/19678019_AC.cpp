#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define Swap(x, y, Type) { \
    Type Tmp = (x); \
    (x) = (y); \
    (y) = Tmp; \
}
typedef long long ll;
typedef unsigned long long ull;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
typedef pair <int, pii> piii;
const int inf = 1e9;

int n;
set <int> s;
vector <int> v;
int A[102][102];
bool visited[101][101];
int dp[101][101];

bool dfs(int r, int c, int left, int right) {
    visited[r][c] = true;
    if (A[r][c] < left || A[r][c] > right) return false;
    if (r == n && c == n) return true;
    int ret = false;
    if (!visited[r+1][c]) ret = ret || dfs(r + 1, c, left, right);
    if (!visited[r-1][c]) ret = ret || dfs(r - 1, c, left, right);
    if (!visited[r][c+1]) ret = ret || dfs(r, c + 1, left, right);
    if (!visited[r][c-1]) ret = ret || dfs(r, c - 1, left, right);
    return ret;
}

int f(int left, int right) {
    if (dp[left][right]) {
        return (dp[left][right] < 0) ? inf : dp[left][right];
    }
    memset(visited, false, sizeof(visited));
    if (!dfs(1, 1, v[left], v[right])) {
        dp[left][right] = -1;
        return inf;
    }
    int res = v[right] - v[left];
    if (res == 0) return 0;
    res = min(res, f(left + 1, right));
    res = min(res, f(left, right - 1));
    return dp[left][right] = res;
}

int main() {
    scanf("%d", &n);
    memset(A, -1, sizeof(A));
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            int a;
            scanf(" %d", &a);
            A[i][j] = a;
            s.insert(a);
        }
    }
    for (int e : s) v.pb(e);
    printf("%d", f(0, v.size() - 1));
    return 0;
}