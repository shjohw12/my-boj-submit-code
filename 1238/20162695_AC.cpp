#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int nmax = 1e3+5;
const int inf = 1e5+5;

vector <pii> g[nmax];
vector <pii> revg[nmax];
int dist[nmax];
int revdist[nmax];
priority_queue < pii, vector <pii>, greater <pii> > pq;
int main() {
    int n, m, x;
    scanf("%d%d%d", &n,&m,&x);
    while (m--) {
        int a, b, c;
        scanf("%d%d%d", &a,&b,&c);
        g[a].pb({c, b});
        revg[b].pb({c, a});
    }
    for (int i = 1; i <= n; i++) {
        dist[i] = inf;
        revdist[i] = inf;
    }
    pq.push({dist[x] = 0, x});
    while (!pq.empty()) {
        pii p = pq.top();
        pq.pop();
        if (p.fi <= dist[p.se]) {
            for (pii next : g[p.se]) {
                if (p.fi + next.fi < dist[next.se]) {
                    pq.push({dist[next.se] = p.fi + next.fi, next.se});
                }
            }
        }
    }
    pq.push({revdist[x] = 0, x});
    while (!pq.empty()) {
        pii p = pq.top();
        pq.pop();
        if (p.fi <= revdist[p.se]) {
            for (pii next : revg[p.se]) {
                if (p.fi + next.fi < revdist[next.se]) {
                    pq.push({revdist[next.se] = p.fi + next.fi, next.se});
                }
            }
        }
    }
    int res = 0;
    for (int i = 1; i <= n; i++) res = max(res, dist[i] + revdist[i]);
    printf("%d", res);
    return 0;
}