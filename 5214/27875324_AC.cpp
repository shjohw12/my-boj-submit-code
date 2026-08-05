#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
#define pb push_back
#define x first
#define y second
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

vector<pi> adj[110110];
int dist[110110];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n,k,m; cin>>n>>k>>m;
    for (int i=1; i<=m; i++) {
        for (int j=0; j<k; j++) {
            int a; cin>>a;
            adj[a].pb(pi(0, n+i));
            adj[n+i].pb(pi(1, a));
        }
    }
    memset(dist, 0x3f, sizeof dist);
    priority_queue<pi,vector<pi>,greater<pi> > pq;
    pq.push(pi(dist[1]=0, 1));
    while (sz(pq)) {
        auto [curd, cur] = pq.top(); pq.pop();
        if (dist[cur] != curd) continue;
        for (auto &[nxtd, nxt] : adj[cur]) {
            if (dist[nxt] > curd + nxtd) {
                pq.push(pi(dist[nxt]=curd+nxtd, nxt));
            }
        }
    }
    if (dist[n] == inf) cout<<-1<<'\n';
    else cout<<dist[n]+1<<'\n';
    return 0;
}