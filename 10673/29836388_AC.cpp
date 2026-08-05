#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

using P = pair<pi,int>;

vector<P> adj[1010];
pi dist[1010];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n,st,en; cin>>st>>en>>n;

    for (int i=1; i<=n; i++) {
        int cost, tt; cin>>cost>>tt;
        vector<int> v(tt);
        for (auto &j : v) cin>>j;
        for (int j=0; j<tt; j++) {
            int x = v[j];
            for (int k=j+1; k<tt; k++) {
                int y = v[k];
                adj[x].push_back(P(pi(cost, k-j), y));
            }
        }
    }

    memset(dist, 0x3f, sizeof(dist));
    priority_queue<P,vector<P>,greater<P>> pq;

    pq.push(P(dist[st] = pi(0,0), st));

    while (sz(pq)) {
        auto [curd, cur] = pq.top(); pq.pop();
        if (dist[cur] != curd) continue;
        for (auto &[nxtd, nxt] : adj[cur]) {
            if (dist[nxt] > pi(curd.first + nxtd.first, curd.second + nxtd.second)) {
                pq.push(P(dist[nxt] = pi(curd.first + nxtd.first, curd.second + nxtd.second), nxt));
            }
        }
    }

    if (dist[en].first == inf) cout<<"-1 -1\n";
    else {
        cout<<dist[en].first<<' '<<dist[en].second<<'\n';
    }

    return 0;
}