#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 5e3+5;
const int inf = 1e9;

vector <pii> adj[N];
int dist[N], pdist[N], inq[N];
queue <pii> q;
int main() {
    int n,m,p;
    scanf("%d%d%d",&n,&m,&p);
    while (m--) {
        int a,b,c;
        scanf("%d%d%d",&a,&b,&c);
        adj[a].pb({c, b});
        adj[b].pb({c, a});
    }
    for (int i=1; i<=n; i++) dist[i] = pdist[i] = inf;
    dist[1] = 0;
    q.push({1, 0});
    while (q.size()) {
        pii cur = q.front();
        q.pop();
        inq[cur.fi] = 0;
        for (pii next : adj[cur.fi]) {
            if (dist[next.se] > cur.se + next.fi) {
                dist[next.se] = cur.se + next.fi;
                if (!inq[next.se]) {
                    inq[next.se] = 1;
                    q.push({next.se, dist[next.se]});
                }
            }
        }
    }
    pdist[p] = 0;
    q.push({p, 0});
    while (q.size()) {
        pii cur = q.front();
        q.pop();
        inq[cur.fi] = 0;
        for (pii next : adj[cur.fi]) {
            if (pdist[next.se] > cur.se + next.fi) {
                pdist[next.se] = cur.se + next.fi;
                if (!inq[next.se]) {
                    inq[next.se] = 1;
                    q.push({next.se, pdist[next.se]});
                }
            }
        }
    }
    printf("%s\n", (dist[n] == dist[p]+pdist[n]) ? "SAVE HIM" : "GOOD BYE");
    return 0;
}