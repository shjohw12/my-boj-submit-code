#include <bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;

vector<int> adj[2020], rev[2020];
bool visited[2020];
vector<int> post;
int sccinv[2020];
int cnt;

void dfs(int cur) {
    visited[cur] = true;
    for (auto &nxt : rev[cur]) {
        if (!visited[nxt]) dfs(nxt);
    }
    post.pb(cur);
}

void dfs2(int cur) {
    visited[cur] = false;
    sccinv[cur] = cnt;
    for (auto &nxt : adj[cur]) {
        if (visited[nxt]) dfs2(nxt);
    }
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    while (1) {
        int n,m; cin>>n>>m;
        if (cin.eof()) break;
        post.clear();
        for (int i=2; i<=2*n+1; i++) {
            adj[i].clear();
            rev[i].clear();
        }
        while (m--) {
            int a,b; cin>>a>>b;
            a = a > 0 ? a*2 : -a*2+1;
            b = b > 0 ? b*2 : -b*2+1;
            int aa = a&1 ? a^1 : a|1;
            int bb = b&1 ? b^1 : b|1;
            adj[aa].pb(b);
            rev[b].pb(aa);
            adj[bb].pb(a);
            rev[a].pb(bb);
        }
        for (int i=2; i<=2*n+1; i++) {
            sort(ahen(adj[i]));
            sort(ahen(rev[i]));
            adj[i].erase(unique(ahen(adj[i])), adj[i].end());
            rev[i].erase(unique(ahen(rev[i])), rev[i].end());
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
        int res = 1;
        for (int i=1; i<=n; i++) {
            if (sccinv[i*2] == sccinv[i*2+1]) {
                res = 0;
                break;
            }
        }
        cout << res << '\n';
    }
    return 0;
}