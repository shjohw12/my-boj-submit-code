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

int n,k;
vector<int> adj[1001001];
int par[1001001];
vector<bool> chk(1001001);
int vtx;
int cycle;

void dfs(int cur, int p=-1) {
    ++vtx;
    for (auto &nxt : adj[cur]) {
        if (nxt == p) continue;
        if (chk[nxt]) continue;
        if (par[nxt]) {
            for (int i=cur; i!=nxt; i=par[i]) {
                ++cycle;
                chk[i] = 1;
            }
            chk[nxt] = 1;
            ++cycle;
        }
        else dfs(nxt, par[nxt]=cur);
    }
}


signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    cin>>n>>k;
    for (int i=1; i<=n; i++) {
        int a; cin>>a;
        if (i == a) continue;
        adj[i].pb(a);
        adj[a].pb(i);
    }
    for (int i=1; i<=n; i++) {
        sort(all(adj[i]));
        adj[i].erase(unique(all(adj[i])), adj[i].end());
    }
    int res = 1;
    for (int i=1; i<=n; i++) {
        if (par[i]) continue;
        par[i] = -1;
        vtx = cycle = 0;
        dfs(i);
        if (cycle == 0) {
            res = res*k%mod;
            for (int tt=0; tt<vtx-1; tt++) res=res*(k-1)%mod;
        }
        else {
            assert(cycle >= 3);
            int dp1 = k*(k-1)%mod, dp2 = 0;
            for (int tt=2; tt<cycle; tt++) {
                int tmp = dp1;
                dp1 = dp2*(k-1)%mod + dp1*(k-2)%mod;
                if (dp1 >= mod) dp1 -= mod;
                dp2 = tmp;
            }
            for (int tt=0; tt<vtx-cycle; tt++) {
                dp1 = dp1*(k-1)%mod;
            }
            res = res*dp1%mod;
        }
    }
    cout<<res<<'\n';
    return 0;
}