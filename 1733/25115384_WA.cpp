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

pii A[N+5];
int root[N+5];
int vcnt[N+5];
int ecnt[N+5];
vector<pii> adj[N+5];
bool visited[N+5];
int res[N+5];

int Find(int x) {
    return root[x] == x ? x : root[x] = Find(root[x]);
}

void dfs(int cur, bool b) {
    visited[cur] = true;
    for (auto &nxt : adj[cur]) {
        if (b) {
            res[nxt.se] = cur;
            if (!visited[nxt.fi]) dfs(nxt.fi, false);
            b = false;
        }
        else {
            res[nxt.se] = nxt.fi;
            if (!visited[nxt.fi]) dfs(nxt.fi, false);
        }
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
        cin>>A[i].fi>>A[i].se;
        adj[A[i].fi].pb(mp(A[i].se, i));
        adj[A[i].se].pb(mp(A[i].fi, i));
        int fa=Find(A[i].fi), fb=Find(A[i].se);
        if (fa==fb) {
            ecnt[fa]++;
            continue;
        }
        root[fa] = fb;
        ecnt[fb] += ecnt[fa]+1;
        vcnt[fb] += vcnt[fa];
    }
    vector<bool> flag(N+5, false);
    bool yes = true;
    for (int i=1; i<=N; i++) {
        int f = Find(i);
        if (flag[f]) continue;
        flag[f] = true;
        if (ecnt[f] != vcnt[f] && ecnt[f] != vcnt[f]-1) {
            yes = false;
            break;
        }
    }
    if (!yes) {
        cout<<-1<<'\n';
        // for (int i=1; i<=n; i++) cout<<-1<<'\n';
        return 0;
    }
    for (int i=1; i<=N; i++) {
        int f = Find(i);
        if (!visited[i]) dfs(i, ecnt[f]==vcnt[f] ? false : true);
    }
    for (int i=1; i<=n; i++) cout<<res[i]<<'\n';
    return 0;
}