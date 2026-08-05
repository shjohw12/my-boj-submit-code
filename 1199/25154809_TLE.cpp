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

vector<pii> adj[1010];
int deg[1010];
vector<int> res;

void dfs(int cur) {
    for (auto &nxt : adj[cur]) {
        if (!deg[cur]) break;
        if (!nxt.fi) continue;
        int t = nxt.fi;
        deg[cur]--; deg[nxt.fi]--;
        nxt.fi = adj[nxt.fi][nxt.se].fi = 0;
        dfs(t);
    }
    res.pb(cur);
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n; cin>>n;
    int A[1010][1010];
    for (int i=1; i<=n; i++) {
        for (int j=1; j<=n; j++) {
            cin>>A[i][j];
        }
    }
    for (int i=1; i<n; i++) {
        for (int j=i+1; j<=n; j++) {
            while (A[i][j]--) {
                adj[i].pb(mp(j, zmrl(adj[j])));
                adj[j].pb(mp(i, zmrl(adj[i])-1));
                deg[i]++; deg[j]++;
            }
        }
    }
    for (int i=1; i<=n; i++) {
        if (deg[i]&1) {
            cout<<-1<<'\n';
            return 0;
        }
    }
    dfs(1);
    for (int i=1; i<=n; i++) {
        if (deg[i]) {
            cout<<-1<<'\n';
            return 0;
        }
    }
    for (auto &c : res) {
        cout<<c<<' ';
    }
    cout<<'\n';
    return 0;
}