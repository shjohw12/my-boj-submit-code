#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
#define x first
#define y second
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

vector<pi> adj[100100];
int dist[100100];
int par[100100];
int rnk[100100];
int up[100100];

int Find(int x) {
    while (par[x] != x) x = par[x];
    return x;
}

void Union(int st, int en, int w) {
    st = Find(st), en = Find(en);
    if (st == en) return;
    if (rnk[st] > rnk[en]) swap(st, en);
    par[st] = en;
    up[st] = w;
    if (rnk[st] == rnk[en]) rnk[en]++;
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);


    int n,m,k,q; cin>>n>>m>>k>>q;
    using ti = tuple<int,int,int>;
    vector<ti> edge(m);
    for (auto &[_,a,b] : edge) {
        int c; cin>>a>>b>>c;
        adj[a].push_back(pi(b,c));
        adj[b].push_back(pi(a,c));
    }
    priority_queue<pi,vector<pi>,greater<pi> > pq;
    memset(dist, 0x3f, sizeof dist);
    while (k--) {
        int a; cin>>a;
        pq.push(pi(dist[a]=0, a));
    }
    while (sz(pq)) {
        auto [curd, cur] = pq.top(); pq.pop();
        if (dist[cur] != curd) continue;
        for (auto &[nxt, nxtd] : adj[cur]) {
            if (dist[nxt] > curd + nxtd) {
                pq.push(pi(dist[nxt]=curd+nxtd, nxt));
            }
        }
    }

    for (auto &[w,a,b] : edge) {
        w = min(dist[a], dist[b]);
    }

    sort(all(edge), greater<ti>());

    iota(par+1, par+n+1, 1);
    memset(up, -1, sizeof up);

    for (auto &[w,a,b] : edge) {
        Union(a,b,w);
    }

    while (q--) {
        int st,en; cin>>st>>en;
        int res = inf;
        while (st != en) {
            if (up[st] < up[en]) swap(st, en);
            res = min(res, up[st]);
            st = par[st];
        }
        cout<<res<<'\n';
    }

    return 0;
}