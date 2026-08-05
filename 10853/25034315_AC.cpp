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
using pp = pair<pii, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n,m,k; cin>>n>>m>>k;
    int K[10010];
    for (int i=1; i<=k; i++) cin>>K[i];
    map<pii, int> M;
    for (int i=1; i<k; i++) {
        M[mp(K[i], K[i+1])] = inf;
    }
    vector<pp> edge;
    vector<pii> adj[10010];
    while (m--) {
        int a,b,c; cin>>a>>b>>c;
        adj[a].pb(mp(c,b));
        adj[b].pb(mp(c,a));
        edge.pb(mp(mp(a,b), c));
        edge.pb(mp(mp(b,a), c));
        auto it = M.find(mp(a,b));
        if (it != M.end()) {
            it->se = min(it->se, c);
        }
        it = M.find(mp(b,a));
        if (it != M.end()) {
            it->se = min(it->se, c);
        }
    }
    int dist[10010], rdist[10010];
    memset(dist, 0x3f, sizeof(dist));
    memset(rdist, 0x3f, sizeof(rdist));
    priority_queue<pii, vector<pii>, greater<pii> > pq;
    dist[1] = 0;
    pq.push(mp(0, 1));
    while (zmrl(pq)) {
        auto cur = pq.top(); pq.pop();
        if (dist[cur.se] != cur.fi) continue;
        for (auto &nxt : adj[cur.se]) {
            if (dist[nxt.se] > dist[cur.se] + nxt.fi) {
                pq.push(mp(dist[nxt.se]=dist[cur.se]+nxt.fi, nxt.se));
            }
        }
    }
    rdist[n] = 0;
    pq.push(mp(0, n));
    while (zmrl(pq)) {
        auto cur = pq.top(); pq.pop();
        if (rdist[cur.se] != cur.fi) continue;
        for (auto &nxt : adj[cur.se]) {
            if (rdist[nxt.se] > rdist[cur.se] + nxt.fi) {
                pq.push(mp(rdist[nxt.se]=rdist[cur.se]+nxt.fi, nxt.se));
            }
        }
    }
    int x = dist[n];
    int res = 0;
    for (auto &cur : edge) {
        int a = cur.fi.fi, b = cur.fi.se;
        auto it = M.find(mp(a,b));
        if (it != M.end() && it->se == cur.se) {
            M.erase(it);
            continue;
        }
        if (dist[a]+cur.se+rdist[b] == x) {
            res = 1;
            break;
        }
    }
    cout<<(res ? "yes" : "no")<<'\n';
    return 0;
}