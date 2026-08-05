#include<bits/stdc++.h>
#define int long long
#define zmrl(x) signed((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define fi first
#define se second
using namespace std;
using pii = pair<int,int>;
const int S = 0, T = 801;
vector<int> adj[805];
    int flow[805][805], cap[805][805], cost[805][805];
signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n,m; cin>>n>>m;

    for (int i=1; i<=n; i++) {
        adj[S].pb(i);
        adj[i].pb(S);
        cap[S][i] = 1;
        flow[i][S] = flow[S][i] = cap[i][S] = cost[i][S] = cost[S][i] = 0;
    }
    for (int i=n+1; i<=n+m; i++) {
        adj[i].pb(T);
        adj[T].pb(i);
        cap[i][T] = 1;
        flow[i][T] = flow[T][i] = cap[T][i] = cost[i][T] = cost[T][i] = 0;
    }
    for (int i=1; i<=n; i++) {
        int k; cin>>k;
        while (k--) {
            int a,b; cin>>a>>b;
            a+=n;
            adj[i].pb(a);
            adj[a].pb(i);
            cap[i][a] = 1;
            cap[a][i] = 0;
            cost[i][a] = b;
            cost[a][i] = -b;
            flow[i][a] = flow[a][i] = 0;
        }
    }
    int prv[805], dist[805];
    bool inq[805];
    int res1=0, res2=0;
    while (1) {
        memset(prv, -1, sizeof(prv));
        memset(dist, 0x3f, sizeof(dist));
        memset(inq, 0, sizeof(inq));
        queue<int> q;
        dist[S] = 0;
        q.push(S);
        while (zmrl(q)) {
            int cur = q.front(); q.pop();
            inq[cur] = false;
            for (auto &nxt : adj[cur]) {
                if (cap[cur][nxt] - flow[cur][nxt] > 0 && dist[nxt] > dist[cur] + cost[cur][nxt]) {
                    dist[nxt] = dist[cur] + cost[cur][nxt];
                    prv[nxt] = cur;
                    if (!inq[nxt]) {
                        q.push(nxt);
                        inq[nxt] = true;
                    }
                }
            }
        }
        if (prv[T] == -1) break;
        int fl = n;
        for (int i=T; i!=S; i=prv[i]) {
            fl = min(fl, cap[prv[i]][i] - flow[prv[i]][i]);
        }
        res1 += fl;
        for (int i=T; i!=S; i=prv[i]) {
            res2 += fl*cost[prv[i]][i];
            flow[prv[i]][i] += fl;
            flow[i][prv[i]] -= fl;
        }
    }
    cout<<res1<<'\n'<<res2<<'\n';
    return 0;
}