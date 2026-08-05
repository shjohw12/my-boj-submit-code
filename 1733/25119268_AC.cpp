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
const int N = 1e6;

int root[N+5];
int vcnt[N+5];
int ecnt[N+5];
vector<pii> adj[N+5];
int par[N+5];
bool visited[N+5];
bool iscycle[N+5];
bool isused[N+5];
int res[N+5];

int Find(int x) {
    return root[x] == x ? x : root[x] = Find(root[x]);
}

void dfs(int cur) {
    for (auto &nxt : adj[cur]) {
        if (isused[nxt.se]) continue;
        isused[nxt.se] = true;
        if (par[nxt.fi]) {
            for (int i=cur; i!=nxt.fi; i=par[i]) {
                iscycle[i] = true;
            }
            iscycle[nxt.fi] = true;
            continue;
        }
        par[nxt.fi] = cur;
        dfs(nxt.fi);
    }
}

void dfs2(int cur, bool tree) {
    visited[cur] = true;
    for (auto &nxt : adj[cur]) {
        if (isused[nxt.se]) continue;
        isused[nxt.se] = true;
        if (tree) {
            res[nxt.se] = nxt.fi;
        }
        else {
            if (iscycle[nxt.fi]) {
                res[nxt.se] = cur;
            }
            else {
                res[nxt.se] = nxt.fi;
            }
        }
        if (!visited[nxt.fi]) dfs2(nxt.fi, tree);
    }
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n; cin>>n;
    for (int i=1; i<=N; i++) {
        root[i] = i;
        vcnt[i] = 1;
    }
    for (int i=1; i<=n; i++) {
        int a,b; cin>>a>>b;
        adj[a].pb(mp(b, i));
        adj[b].pb(mp(a, i));
        int fa=Find(a), fb=Find(b);
        if (fa==fb) {
            ecnt[fb]++;
        }
        else {
            root[fa] = fb;
            ecnt[fb] += ecnt[fa]+1;
            vcnt[fb] += vcnt[fa];
        }
        if (ecnt[fb] != vcnt[fb] && ecnt[fb] != vcnt[fb]-1) {
            cout<<-1<<'\n';
            return 0;
        }
    }
    for (int i=1; i<=N; i++) {
        if (!par[i]) {
            par[i] = -1;
            dfs(i);
        }
    }
    memset(isused, false, sizeof(isused));
    for (int i=1; i<=N; i++) {
        if (visited[i]) continue;
        int f = Find(i);
        if (ecnt[f] == vcnt[f]-1) {
            dfs2(i, true);
        }
        else {
            if (iscycle[i]) dfs2(i, false);
        }
    }
    for (int i=1; i<=n; i++) cout<<res[i]<<'\n';
    return 0;
}