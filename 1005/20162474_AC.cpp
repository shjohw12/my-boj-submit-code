#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int nmax = 1e3+5;

int cost[nmax];
int pcost[nmax];
vector <int> g[nmax];
queue <pii> q;
int in[nmax];
int main() {
    int TC;
    scanf("%d", &TC);
    for (int tc = 1; tc <= TC; tc++) {
        int n, k, w;
        scanf("%d%d", &n,&k);
        for (int i = 1; i <= n; i++) {
            scanf("%d", cost+i);
            g[i].clear();
            in[i] = 0;
            pcost[i] = 0;
        }
        while (k--) {
            int a, b;
            scanf("%d%d", &a,&b);
            g[a].pb(b);
            in[b]++;
        }
        scanf("%d", &w);
        for (int i = 1; i <= n; i++) {
            if (in[i] == 0) q.push({i, 0});
        }
        while (!q.empty()) {
            pii p = q.front();
            q.pop();
            p.se += cost[p.fi];
            if (p.fi == w) {
                printf("%d\n", p.se);
                break;
            }
            for (int next : g[p.fi]) {
                pcost[next] = max(pcost[next], p.se);
                if (--in[next] == 0) q.push({next, pcost[next]});
            }
        }
        while (!q.empty()) q.pop();
    }
    return 0;
}