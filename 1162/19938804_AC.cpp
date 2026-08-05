#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef unsigned long long ull;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
typedef pair <ll, pii> plii; // < dist, <vtx, k> >
const int nsize = 1e4+5;
const ll inf = 1e18;

vector <pii> g[nsize];
ll dist[nsize][21];
priority_queue < plii, vector <plii>, greater <plii> > pq;

int main() {
    int n, m, k;
    scanf("%d%d%d", &n,&m,&k);
    while (m--) {
        int a, b, c;
        scanf("%d%d%d", &a,&b,&c);
        g[a].pb({c, b});
        g[b].pb({c, a});
    }
    for (int i = 0; i <= k; i++) dist[1][i] = 0;
    for (int i = 2; i <= n; i++) {
        for (int j = 0; j <= k; j++) dist[i][j] = inf;
    }
    pq.push({0, {1, 0}});
    while (!pq.empty()) {
        plii p = pq.top();
        pq.pop();
        if (p.fi <= dist[p.se.fi][p.se.se]) {
            for (pii cp : g[p.se.fi]) {
                if (p.fi + cp.fi < dist[cp.se][p.se.se]) {
                    dist[cp.se][p.se.se] = p.fi + cp.fi;
                    pq.push({p.fi + cp.fi, {cp.se, p.se.se}});
                }
                if (p.se.se < k && p.fi < dist[cp.se][p.se.se+1]) {
                    dist[cp.se][p.se.se+1] = p.fi;
                    pq.push({p.fi, {cp.se, p.se.se+1}});
                }
            }
        }
    }
    ll res = dist[n][0];
    for (int i = 1; i <= k; i++) res = min(res, dist[n][i]);
    printf("%lld", res);
    return 0;
}