#include <bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;

vector<string> zip;
vector<int> adj[105], rev[105];
bool visited[105];
vector<int> post;
int cnt;
vector<int> scc[105];
int sccinv[105], sccind[105];

int getidx(string x) {
    return lower_bound(ahen(zip), x) - zip.begin();
}

void dfs(int cur) {
    visited[cur] = true;
    for (auto &nxt : rev[cur]) {
        if (!visited[nxt]) dfs(nxt);
    }
    post.pb(cur);
}

void dfs2(int cur) {
    scc[cnt].pb(cur);
    sccinv[cur] = cnt;
    visited[cur] = false;
    for (auto &nxt : adj[cur]) {
        if (visited[nxt]) dfs2(nxt);
    }
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    while (1) {
        int n; cin>>n;
        if (!n) break;
        zip.clear();
        post.clear();
        cnt = 0;
        for (int i=0; i<=n; i++) {
            adj[i].clear();
            rev[i].clear();
            visited[i] = false;
            scc[i].clear();
            sccind[i] = 0;
        }
        vector<string> v[105];
        for (int i=1; i<=n; i++) {
            string s; cin>>s;
            v[i].pb(s);
            zip.pb(s);
            while (cin.get() != '\n') {
                cin>>s; v[i].pb(s);
                zip.pb(s);
            }
        }
        sort(ahen(zip));
        zip.erase(unique(ahen(zip)), zip.end());
        for (int i=1; i<=n; i++) {
            int nxt = getidx(v[i][0]);
            for (auto &ccur : v[i]) {
                int cur = getidx(ccur);
                adj[cur].pb(nxt);
                rev[nxt].pb(cur);
            }
        }
        for (int i=0; i<n; i++) {
            sort(ahen(adj[i]));
            adj[i].erase(unique(ahen(adj[i])), adj[i].end());
            sort(ahen(rev[i]));
            rev[i].erase(unique(ahen(rev[i])), rev[i].end());
        }
        for (int i=0; i<n; i++) {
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
            int nxt = getidx(v[i][0]);
            for (int j=1; j<zmrl(v[i]); j++) {
                int cur = getidx(v[i][j]);
                if (sccinv[cur] != sccinv[nxt]) {
                    sccind[sccinv[nxt]]++;
                }
            }
        }
        vector<string> res;
        for (int i=1; i<=cnt; i++) {
            if (zmrl(scc[i]) <= 1 && sccind[i]) continue;
            for (auto &cur : scc[i]) {
                res.pb(zip[cur]);
            }
        }
        sort(ahen(res));
        cout << zmrl(res) << '\n';
        for (auto &cur : res) cout << cur << ' ';
        cout << '\n';
    }
    return 0;
}