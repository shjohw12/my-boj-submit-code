#include <bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;

vector<char> zip;
int getidx[30];
string s[105];
bool edge[30][30];
vector<int> adj[30];
int ind[30];
bool visited[30], finished[30], cycle;

void dfs(int cur) {
    visited[cur] = true;
    for (auto &next : adj[cur]) {
        if (!visited[next]) dfs(next);
        else {
            if (!finished[next]) {
                cycle = true;
                break;
            }
        }
    }
    finished[cur] = true;
}

void f(int le, int ri, int idx) {
    if (le==ri) return;
    if (idx == zmrl(s[le])) {
        f(le+1, ri, idx);
        return;
    }
    for (int i=le+1; i<=ri; i++) {
        if (idx == zmrl(s[i])) {
            cycle = true;
            return;
        }
    }
    int prv = le;
    for (int i=le+1; i<=ri; i++) {
        if (idx >= zmrl(s[i])) continue;
        int l = getidx[s[i-1][idx]-'a'], r = getidx[s[i][idx]-'a'];
        if (l != r) {
            if (!edge[l][r]) {
                ind[r]++;
                edge[l][r] = true;
                adj[l].pb(r);
            }
            f(prv, i-1, idx+1);
            prv = i;
        }
    }
    f(prv, ri, idx+1);
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n; cin>>n;
    for (int i=1; i<=n; i++) {
        cin>>s[i];
        for (auto &c : s[i]) {
            zip.pb(c);
        }
    }
    sort(ahen(zip));
    zip.erase(unique(ahen(zip)), zip.end());
    for (int i=0; i<zmrl(zip); i++) {
        getidx[zip[i]-'a'] = i;
    }
    f(1, n, 0);
    if (cycle) {
        cout << '!';
        return 0;
    }
    for (int i=0; i<zmrl(zip); i++) {
        if (!visited[i]) {
            dfs(i);
            if (cycle) {
                cout << '!';
                return 0;
            }
        }
    }
    queue<pii> q;
    vector<pii> res;
    for (int i=0; i<zmrl(zip); i++) {
        if (!ind[i]) {
            q.push({1, i});
            res.pb({1, i});
        }
    }
    while (zmrl(q)) {
        pii cur = q.front(); q.pop();
        for (auto &next : adj[cur.se]) {
            if (!--ind[next]) {
                q.push({cur.fi+1, next});
                res.pb({cur.fi+1, next});
            }
        }
    }
    if (res.back().fi != zmrl(zip)) {
        cout << '?';
        return 0;
    }
    for (auto &cur : res) {
        cout << zip[cur.se];
    }
    return 0;
}