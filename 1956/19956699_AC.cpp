#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef unsigned long long ull;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int nsize = 405;
const int inf = 1e9;

int dist[nsize][nsize];
int main() {
    int n, e;
    scanf("%d%d", &n, &e);
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            dist[i][j] = inf;
        }
    }
    while (e--) {
        int a, b, c;
        scanf("%d%d%d", &a, &b, &c);
        dist[a][b] = c;
    }
    for (int k = 1; k <= n; k++) {
        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= n; j++) {
                dist[i][j] = min(dist[i][j],
                dist[i][k] + dist[k][j]);
            }
        }
    }
    int res = inf;
    for (int i = 1; i <= n; i++) res = min(res, dist[i][i]);
    printf("%d", (res == inf) ? -1 : res);
    return 0;
}