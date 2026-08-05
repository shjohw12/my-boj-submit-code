#include <bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;

vector<int> adj[100100];
map<int, int> inv;
int par[100100];

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n,k; cin>>n>>k;
    for (int i=1; i<=n; i++) {
        int cur = 0;
        string s; cin>>s;
        for (int j=0; j<k; j++) {
            if (s[j] == '1') cur |= (1<<j);
        }
        for (int j=0; j<k; j++) {
            auto it = inv.find(cur^(1<<j));
            if (it == inv.end()) continue;
            adj[i].pb(it->se);
            adj[it->se].pb(i);
        }
        inv[cur] = i;
    }
    queue<int> q;
    q.push(1);
    par[1] = -1;
    while (q.size()) {
        int cur = q.front(); q.pop();
        for (auto &next : adj[cur]) {
            if (par[next]) continue;
            par[next] = cur;
            q.push(next);
        }
    }
    int m; cin>>m;
    while (m--) {
        int a; cin>>a;
        if (!par[a]) {
            cout << -1 << '\n';
            continue;
        }
        vector<int> res;
        for (; a>0; a=par[a]) res.pb(a);
        for (int i=zmrl(res)-1; i>=0; i--) cout << res[i] << ' ';
        cout << '\n';
    }
    return 0;
}