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
const int N = 10010;
const int M = 100100;

// N : 정점 개수
// M : 간선 개수

vector<int> adj[N];
int num;
int pre[N], low[N];
pi edge[M];
int top=-1;
vector<pi> brg;
int bcc_num;
vector<pi> bcc[N];
vector<int> cut;
vector<bool> iscut(N);

void dfs(int cur, int p=-1) {
    int chd = 0;
    int flag = 0;
    low[cur] = pre[cur] = ++num;
    for (auto &nxt : adj[cur]) {
        if (nxt == p) continue;

        if (pre[cur] > pre[nxt]) edge[++top] = pi(cur,nxt);

        // tree edge
        if (!pre[nxt]) {
            ++chd;
            dfs(nxt, cur);
            low[cur] = min(low[cur], low[nxt]);
            // bcc
            if (pre[cur] <= low[nxt]) {
                flag = 1;
                ++bcc_num;
                while (edge[top] != pi(cur,nxt)) {
                    bcc[bcc_num].pb(edge[top]);
                    --top;
                }
                bcc[bcc_num].pb(edge[top]);
                --top;
                // bridge
                if (pre[cur] < low[nxt]) {
                    brg.pb(pi(cur, nxt));
                }
            }
        }
        // back edge
        else {
            low[cur] = min(low[cur], pre[nxt]);
        }
    }
    // cut
    if (~p) {
        if (flag) {
            cut.pb(cur);
            iscut[cur] = 1;
        }
    }
    else {
        if (chd >= 2) {
            cut.pb(cur);
            iscut[cur] = 1;
        }
    }
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n,m; cin>>n>>m;
    while (m--) {
        int a,b; cin>>a>>b;
        adj[a].pb(b); adj[b].pb(a);
    }
    for (int i=1; i<=n; i++) {
        if (!pre[i]) dfs(i);
    }
    cout<<sz(cut)<<'\n';
    sort(all(cut));
    for (auto &i : cut) cout<<i<<' ';
    cout<<'\n';
    return 0;
}