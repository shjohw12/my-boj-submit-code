#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int nmax = 2e5+5;

bool visited[29][29];
double aa, bb, cc, dd;
double res = 0.0;

void dfs(int x, int y, int n, double p) {
    if (n == 0) {
        res += p;
        return;
    }
    visited[x][y] = true;
    if (!visited[x-1][y]) {
        dfs(x-1, y, n-1, p*dd);
    }
    if (!visited[x+1][y]) {
        dfs(x+1, y, n-1, p*cc);
    }
    if (!visited[x][y-1]) {
        dfs(x, y-1, n-1, p*bb);
    }
    if (!visited[x][y+1]) {
        dfs(x, y+1, n-1, p*aa);
    }
    visited[x][y] = false;
}

int main() {
    int n, a, b, c, d;
    scanf("%d %d %d %d %d", &n,&a,&b,&c,&d);
    aa = a / 100.0;
    bb = b / 100.0;
    cc = c / 100.0;
    dd = d / 100.0;
    dfs(14, 14, n, 1.0);
    printf("%.10lf", res);
    return 0;
}