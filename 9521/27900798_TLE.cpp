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
int A[N];
int root[N];
int vcnt[N];
int ecnt[N];
vector<int> adj[N];
int par[N];
int cycle;

int Find(int x) {
    return root[x] == x ? x : root[x] = Find(root[x]);
}

void dfs(int cur, int p=-1) {
    for (auto &nxt : adj[cur]) {
        if (nxt == p) continue;
        if (par[nxt]) {
            for (int i=cur; i!=nxt; i=par[i]) {
                ++cycle;
            }
            ++cycle;
            return;
        }
        dfs(nxt, par[nxt]=cur);
        if (cycle) return;
    }
}

int pw(int a, int b) {
    if (b==0) return 1;
    if (b==1) return a;
    int p = pw(a, b>>1);
    if (b&1) return p*p%mod*a%mod;
    return p*p%mod;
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
        if (A[f] == i) continue;
        int fi = Find(i), ff = Find(f);
        if (fi == ff) {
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
    int res = 1;
    vector<bool> chk(n+5, 0);
    for (int i=1; i<=n; i++) {
        int f = Find(i);
        if (chk[f]) continue;
        chk[f] = 1;
        if (vcnt[f] >= 2 && k == 1) {
            cout<<0<<'\n';
            return 0;
        }
        assert(vcnt[f] == ecnt[f] || vcnt[f] == ecnt[f] + 1);
        if (vcnt[f] == ecnt[f] + 1) {
            res = res*k%mod*pw(k-1, vcnt[f]-1)%mod;
            continue;
        }
        par[i] = i;
        cycle = 0;
        dfs(i);
        assert(cycle >= 3);
        int dp1 = k*(k-1)%mod, dp2 = 0;
        for (int i=2; i<cycle; i++) {
            int tmp = dp1;
            dp1 = dp2*(k-1)%mod + dp1*(k-2)%mod;
            if (dp1 >= mod) dp1 -= mod;
            dp2 = tmp;
        }
        dp1 = dp1*pw(k-1, vcnt[f]-cycle)%mod;
        res = res*dp1%mod;
    }
    cout<<res<<'\n';
    return 0;
}