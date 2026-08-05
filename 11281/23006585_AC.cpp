#include <bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;

vector<int> adj[20020], rev[20020];
bool visited[20020];
vector<int> post;
int cnt;
vector<int> scc[20020];
int sccinv[20020];

void dfs(int cur) {
    visited[cur] = true;
    for (auto &nxt : rev[cur]) {
        if (!visited[nxt]) dfs(nxt);
    }
    post.pb(cur);
}

void dfs2(int cur) {
    visited[cur] = false;
    scc[cnt].pb(cur);
    sccinv[cur] = cnt;
    for (auto &nxt : adj[cur]) {
        if (visited[nxt]) dfs2(nxt);
    }
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n,m; cin>>n>>m;
    while (m--) {
        int a,b; cin>>a>>b;
        a = a > 0 ? a*2 : -a*2+1;
        b = b > 0 ? b*2 : -b*2+1;
        adj[a&1 ? a^1 : a|1].pb(b);
        rev[b].pb(a&1 ? a^1 : a|1);
        adj[b&1 ? b^1 : b|1].pb(a);
        rev[a].pb(b&1 ? b^1 : b|1);
    }
    for (int i=2; i<=2*n+1; i++) {
        if (!visited[i]) dfs(i);
    }
    reverse(ahen(post));
    for (auto &cur : post) {
        if (visited[cur]) {
            cnt++;
            dfs2(cur);
        }
    }
    for (int i=1; i<=n; i++) {
        if (sccinv[i*2] == sccinv[i*2+1]) {
            cout << 0 << '\n';
            return 0;
        }
    }
    vector<int> res(20020, -1);
    for (int i=cnt; i>=1; i--) {
        for (auto &cur : scc[i]) {
            if (res[cur] == -1) {
                res[cur] = 0;
                res[cur&1 ? cur^1 : cur|1] = 1;
            }
        }
    }
    cout << 1 << '\n';
    for (int i=1; i<=n; i++) {
        cout << res[i*2] << ' ';
    }
    cout << '\n';
    return 0;
}