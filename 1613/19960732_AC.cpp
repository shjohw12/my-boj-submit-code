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
    int n, k;
    scanf("%d%d", &n,&k);
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            dist[i][j] = inf;
        }
    }
    while (k--) {
        int a, b;
        scanf("%d%d", &a,&b);
        dist[a][b] = 1;
    }
    for (int k = 1; k <= n; k++) {
        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= n; j++) {
                dist[i][j] = min(dist[i][j],
                dist[i][k] + dist[k][j]);
            }
        }
    }
    scanf("%d", &k);
    while (k--) {
        int a, b;
        scanf("%d%d", &a,&b);
        if (dist[a][b] < inf) {
            printf("-1\n");
        }
        else if (dist[b][a] < inf) {
            printf("1\n");
        }
        else printf("0\n");
    }
    return 0;
}