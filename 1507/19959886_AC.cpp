#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef unsigned long long ull;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
typedef pair <int, pii> piii;
const int nsize = 21;
const int inf = 1e9;

piii path[nsize*nsize];
int dist[nsize][nsize];
int main() {
    int n;
    scanf("%d", &n);
    int pnum = 0;
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            dist[i][j] = inf;
            int t;
            scanf("%d", &t);
            if (i < j) path[pnum++] = {t, {i, j}};
        }
    }
    sort(path, path+pnum);
    int res = 0;
    for (int i = 0; i < pnum; i++) {
        piii p = path[i];
        int m = inf;
        for (int j = 1; j <= n; j++) {
            m = min(m, dist[p.se.fi][j] + dist[j][p.se.se]);
        }
        if (m < p.fi) {
            printf("-1");
            return 0;
        }
        else if (m > p.fi) {
            res += p.fi;
        }
        dist[p.se.fi][p.se.se] = dist[p.se.se][p.se.fi] = p.fi;
    }
    printf("%d", res);
    return 0;
}