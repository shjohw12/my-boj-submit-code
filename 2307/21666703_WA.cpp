#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int inf = 1e9;

vector <pii> adj[1005];
int edge[5005], inq[1005], dist[1005], cand[5005];
pii prv[1005];
queue <int> q;

int main() {
    int n,m; scanf("%d%d", &n,&m);
    for (int i=1; i<=m; i++) {
        int a,b,c; scanf("%d%d%d", &a,&b,&c);
        adj[a].pb({b, i});
        adj[b].pb({a, i});
        edge[i] = c;
    }
    for (int i=1; i<=n; i++) dist[i] = inf;
    dist[1] = 0;
    q.push(1);
    while (q.size()) {
        int cur = q.front(); q.pop();
        inq[cur] = 0;
        if (cur == n) continue;
        for (pii next : adj[cur]) {
            if (dist[next.fi] > dist[cur] + edge[next.se]) {
                dist[next.fi] = dist[cur] + edge[next.se];
                if (!inq[next.fi]) {
                    q.push(next.fi);
                    inq[next.fi] = 1;
                    prv[next.fi] = {next.se, cur};
                }
            }
        }
    }
    if (dist[n] == inf) {
        printf("-1");
        return 0;
    }
    int root = n;
    while (root > 1) {
        cand[prv[root].fi] = 1;
        root = prv[root].se;
    }
    int d = dist[n], res = 0;
    for (int i=1; i<=m; i++) {
        if (!cand[i]) continue;
        for (int j=2; j<=n; j++) dist[j] = inf;
        q.push(1);
        while (q.size()) {
            int cur = q.front(); q.pop();
            inq[cur] = 0;
            if (cur == n) continue;
            for (pii next : adj[cur]) {
                if (next.se == i) continue;
                if (dist[next.fi] > dist[cur] + edge[next.se]) {
                    dist[next.fi] = dist[cur] + edge[next.se];
                    if (!inq[next.fi]) {
                        q.push(next.fi);
                        inq[next.fi] = 1;
                        prv[next.fi] = {next.se, cur};
                    }
                }
            }
        }
        if (dist[n] == inf) {
            printf("-1");
            return 0;
        }
        res = max(res, dist[n]-d);
    }
    printf("%d\n", res);
    return 0;
}