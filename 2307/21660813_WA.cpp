#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 1e3+5, inf = 1e9;

vector <pii> adj[N];
int dist[N], rdist[N], inq[N];
queue <int> q;
int main() {
    int n,m; scanf("%d%d",&n,&m);
    while (m--) {
        int a,b,c; scanf("%d%d%d", &a,&b,&c);
        adj[a].pb({b,c});
        adj[b].pb({a,c});
    }
    for (int i=1; i<=n; i++) dist[i] = rdist[i] = inf;
    dist[1] = 0; q.push(1);
    while (q.size()) {
        int cur = q.front(); q.pop();
        inq[cur] = 0;
        for (pii next : adj[cur]) {
            if (dist[next.fi] > dist[cur]+next.se) {
                dist[next.fi] = dist[cur]+next.se;
                if (!inq[next.fi]) {
                    q.push({next.fi});
                    inq[next.fi] = 1;
                }
            }
        }
    }
    if (dist[n] == inf) {
        printf("-1");
        return 0;
    }
    rdist[n] = 0; q.push(n);
    while (q.size()) {
        int cur = q.front(); q.pop();
        inq[cur] = 0;
        for (pii next : adj[cur]) {
            if (rdist[next.fi] > rdist[cur]+next.se) {
                rdist[next.fi] = rdist[cur]+next.se;
                if (!inq[next.fi]) {
                    q.push({next.fi});
                    inq[next.fi] = 1;
                }
            }
        }
    }
    q.push(1);
    int res = 0;
    while (q.size()) {
        int cur = q.front(); q.pop();
        if (cur == n) continue;
        priority_queue <int, vector<int>, greater<int> > pq;
        for (pii next : adj[cur]) {
            pq.push(next.se + rdist[next.fi]);
            if (dist[cur] + next.se + rdist[next.fi] == dist[n]) {
                q.push(next.fi);
            }
        }
        int mmin = pq.top(); pq.pop();
        if (pq.empty() || pq.top() >= inf) {
            printf("-1");
            return 0;
        }
        res = max(res, pq.top() - mmin);
    }
    printf("%d\n", res);
    return 0;
}