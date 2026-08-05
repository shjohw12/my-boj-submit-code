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
int edge[5005], inq[1005], dist[1005];
queue <int> q;
int main() {
    int n,m; scanf("%d%d", &n,&m);
    for (int i=1; i<=m; i++) {
        int a,b,c; scanf("%d%d%d", &a,&b,&c);
        adj[a].pb({b, i});
        adj[b].pb({a, i});
        edge[i] = c;
    }
    dist[1] = 0;
    int d = 0, res = 0;
    for (int i=0; i<=m; i++) {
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
                    }
                }
            }
        }
        if (dist[n] == inf) {
            printf("-1");
            return 0;
        }
        if (i) {
            res = max(res, dist[n]-d);
        }
        else {
            d = dist[n];
        }
    }
    printf("%d\n", res);
    return 0;
}