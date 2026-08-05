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

vector<int> adj[200200];
int par[200200];
bitset<200200> isroot;
vector<int> cycle;

void dfs(int cur, int p) {
    for (auto &nxt : adj[cur]) {
        if (nxt == p) continue;
        if (par[nxt]) {
            for (int i=cur; i!=nxt; i=par[i]) {
                cycle.pb(i);
                isroot[i] = true;
            }
            cycle.pb(nxt);
            isroot[nxt] = true;
            return;
        }
        dfs(nxt, par[nxt]=cur);
        if (zmrl(cycle)) return;
    }
}

void dfs2(int cur, int p, int root) {
    par[cur] = root;
    for (auto &nxt : adj[cur]) {
        if (nxt == p || isroot[nxt]) continue;
        dfs2(nxt, cur, root);
    }
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n,q; cin>>n>>q;
    for (int i=1; i<=n; i++) {
        int a,b; cin>>a>>b;
        adj[a].pb(b); adj[b].pb(a);
    }
    par[1] = 1;
    dfs(1, 0);
    for (auto &a : cycle) {
        dfs2(a, 0, a);
    }
    while (q--) {
        int a,b; cin>>a>>b;
        if (par[a] == par[b]) cout<<1<<'\n';
        else cout<<2<<'\n';
    }
    return 0;
}