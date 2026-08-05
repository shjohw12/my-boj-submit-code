#include <bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;
using pp = pair<int, pii>;

vector<string> zip;
vector<int> adj[2525], rev[2525];
bool visited[2525];
vector<int> post;
int sccinv[2525];
int cnt;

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
    sccinv[cur] = cnt;
    visited[cur] = false;
    for (auto &nxt : adj[cur]) {
        if (visited[nxt]) dfs2(nxt);
    }
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n; cin>>n;
    vector<string> v[55];
    for (int i=1; i<=n; i++) {
        string cur; cin>>cur;
        v[i].pb(cur);
        zip.pb(cur);
        int cnt; cin>>cnt;
        while (cnt--) {
            string nxt; cin>>nxt;
            v[i].pb(nxt);
            zip.pb(nxt);
        }
    }
    sort(ahen(zip));
    zip.erase(unique(ahen(zip)), zip.end());
    int sz = zmrl(zip);
    for (int i=1; i<=n; i++) {
        int nxt = getidx(v[i][0]);
        for (int j=1; j<zmrl(v[i]); j++) {
            int cur = getidx(v[i][j]);
            adj[cur].pb(nxt);
            rev[nxt].pb(cur);
        }
    }
    for (int i=0; i<sz; i++) {
        if (!visited[i]) dfs(i);
    }
    reverse(ahen(post));
    for (auto &cur : post) {
        if (visited[cur]) {
            cnt++;
            dfs2(cur);
        }
    }
    vector<pp> edge;
    for (int i=0; i<sz; i++) {
        for (auto &nxt : adj[i]) {
            edge.pb({sccinv[i], {i, nxt}});
        }
    }
    sort(ahen(edge), greater<pp>());
    vector<int> score(sz+5, 1);
    for (auto &cur : edge) {
        if (sccinv[cur.se.se] != sccinv[cur.se.fi]) {
            score[cur.se.se] += score[cur.se.fi];
        }
    }
    string res; cin>>res;
    cout << score[getidx(res)] << '\n';
    return 0;
}