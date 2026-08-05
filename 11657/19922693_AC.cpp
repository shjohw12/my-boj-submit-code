#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef unsigned long long ull;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
typedef pair <ll, int> pli;
const int nsize = 505;
const ll inf = 1e18+5;

ll d[nsize];
vector <pli> g[nsize];
int main() {
    int n, m;
    scanf("%d%d", &n,&m);
    while (m--) {
        int a, b, c;
        scanf("%d%d%d", &a,&b,&c);
        g[a].pb({c, b});
    }
    for (int i = 2; i <= n; i++) d[i] = inf;
    for (int i = 0; i < n-1; i++) {
        for (int j = 1; j <= n; j++) {
            if (d[j] == inf) continue;
            for (pli p : g[j]) {
                d[p.se] = min(d[p.se], d[j] + p.fi);
            }
        }
    }
    for (int j = 1; j <= n; j++) {
        if (d[j] == inf) continue;
        for (pli p : g[j]) {
            if (d[p.se] > d[j] + p.fi) {
                printf("-1");
                return 0;
            }
        }
    }
    for (int i = 2; i <= n; i++) {
        printf("%d\n", (d[i] == inf) ? -1 : d[i]);
    }
    return 0;
}