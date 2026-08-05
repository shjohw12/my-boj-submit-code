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
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

int root[255];
vector<int> adj[255];
int pre[255];
int post[255];
int par[255];
int dist[255][255];
int num;

int Find(int x) {
    return root[x] == x ? x : root[x] = Find(root[x]);
}

void dfs(int cur) {
    pre[cur] = ++num;
    for (auto &nxt : adj[cur]) {
        if (pre[nxt]==0) {
            par[nxt]=cur;
            dfs(nxt);
        }
        else if (pre[nxt] < pre[cur] && post[nxt]==0) {
            for (int i=cur; i!=nxt; i=par[i]) {
                int fx = Find(i), fy = Find(par[i]);
                if (fx != fy) {
                    root[fx] = fy;
                }
            }
        }
    }
    post[cur] = ++num;
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n,m; cin>>n>>m;
    for (int i=1; i<=n; i++) root[i] = i;
    vector<pii> edge;
    while (m--) {
        int a,b,c; cin>>a>>b>>c;
        if (c) {
            int fa = Find(a), fb = Find(b);
            if (fa!=fb) {
                root[fa] = fb;
            }
        }
        else {
            edge.pb(mp(a,b));
        }
    }
    for (auto &e : edge) {
        int fx = Find(e.fi), fy = Find(e.se);
        if (fx!=fy) adj[fx].pb(fy);
    }
    for (int i=1; i<=n; i++) {
        int fi = Find(i);
        if (!pre[fi]) {
            dfs(fi);
        }
    }
    memset(dist, 0x3f, sizeof(dist));
    for (auto &e : edge) {
        int fx = Find(e.fi), fy = Find(e.se);
        if (fx!=fy) dist[fy][fx] = 1;
    }
    for (int k=1; k<=n; k++) {
        for (int i=1; i<=n; i++) {
            for (int j=1; j<=n; j++) {
                if (dist[i][j] > dist[i][k]+dist[k][j]) {
                    dist[i][j] = dist[i][k]+dist[k][j];
                }
            }
        }
    }
    cin>>m;
    while (m--) {
        int a,b; cin>>a>>b;
        int fa=Find(a), fb=Find(b);
        if (dist[fa][fb]==inf) cout<<0<<'\n';
        else cout<<dist[fa][fb]<<'\n';
    }
    return 0;
}