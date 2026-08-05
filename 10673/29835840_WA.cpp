#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

vector<pi> adj[2020];
pi dist[2020];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n,st,en; cin>>n>>st>>en;
    for (int i=1; i<=n; i++) {
        int cost,tt; cin>>cost>>tt;
        while (tt--) {
            int a; cin>>a;
            adj[a].push_back(pi(cost, 1000 + i));
            adj[1000 + i].push_back(pi(0, a));
        }
    }

    memset(dist, 0x3f, sizeof(dist));

    using P = pair<pi,int>;

    priority_queue<P,vector<P>,greater<P>> pq;

    pq.push(P(pi(dist[st] = pi(0, 0)), st));

    while (sz(pq)) {
        auto [curd, cur] = pq.top(); pq.pop();
        if (dist[cur] != curd) continue;
        for (auto &[nxtd, nxt] : adj[cur]) {
            pi nd = pi(curd.first + nxtd, curd.second + 1);
            if (dist[nxt] > nd) {
                pq.push(P(dist[nxt] = nd, nxt));
            }
        }
    }

    if (dist[en].first == inf) cout<<"-1 -1\n";
    else {
        cout<<dist[en].first<<' '<<dist[en].second<<'\n';
    }

    return 0;
}