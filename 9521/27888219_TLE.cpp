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
const int mod = 1e9+7;
const int N = 1001001;

int n,k;
int root[N];
int vcnt[N];
int ecnt[N];
vector<int> adj[N];
int A[N];
int par[N];
vector<int> vtx;
vector<bool> iscycle(N);


int Find(int x) {
    return root[x] == x ? x : root[x] = Find(root[x]);
}

void dfs(int cur, int p=-1) {
    vtx.pb(cur);
    for (auto &nxt : adj[cur]) {
        if (nxt == p) continue;
        if (par[nxt]) {
            for (int i=cur; i!=nxt; i=par[i]) {
                iscycle[i] = 1;
            }
            iscycle[nxt] = 1;
        }
        else dfs(nxt, par[nxt]=cur);
    }
}

int treedfs(int cur, int p=-1) {
    int ret = 1;
    for (auto &nxt : adj[cur]) {
        if (nxt == p || iscycle[nxt]) continue;
        ret = ret*treedfs(nxt,cur)%mod*(k-1)%mod;
    }
    return ret;
}


signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    cin>>n>>k;
    for (int i=1; i<=n; i++) {
        root[i] = i;
        vcnt[i] = 1;
    }
    for (int i=1; i<=n; i++) {
        cin>>A[i];
        int f = A[i];
        if (i == f) continue;
        int fi = Find(i), ff = Find(f);
        if (fi == ff) {
            if (A[f] == i) continue;
            adj[i].pb(f);
            adj[f].pb(i);
            ecnt[fi]++;
        }
        else {
            adj[i].pb(f);
            adj[f].pb(i);
            root[fi] = ff;
            vcnt[ff] += vcnt[fi];
            ecnt[ff] += ecnt[fi] + 1;
        }
    }
    for (int i=1; i<=n; i++) {
        sort(all(adj[i]));
        adj[i].erase(unique(all(adj[i])), adj[i].end());
    }
    int res = 1;
    vector<bool> chk(n+5, 0);
    for (int i=1; i<=n; i++) {
        int f = Find(i);
        if (chk[f]) continue;
        chk[f] = 1;
        assert(vcnt[f] == ecnt[f] || vcnt[f] == ecnt[f] + 1);
        // tree
        if (vcnt[f] == ecnt[f] + 1) {
            res = res*treedfs(i)%mod*k%mod;
            continue;
        }
        vtx.clear();
        if (k==1) {
            cout<<0<<'\n';
            return 0;
        }
        par[i] = i;
        dfs(i);
        assert(0);
        int ret = 1;
        int cnt = 0;
        for (auto &v : vtx) {
            if (!iscycle[v]) ret = ret*treedfs(v)%mod;
            else ++cnt;
        }
        assert(cnt >= 3);
        int dp1 = k*(k-1)%mod, dp2 = 0;
        for (int i=2; i<cnt; i++) {
            int tmp = dp1;
            dp1 = dp2*(k-1)%mod + dp1*(k-2)%mod;
            if (dp1 >= mod) dp1 -= mod;
            dp2 = tmp;
        }
        res = res*ret%mod*dp1%mod;
    }
    cout<<res<<'\n';
    return 0;
}