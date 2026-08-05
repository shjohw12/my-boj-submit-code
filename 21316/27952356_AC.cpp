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

vector<int> adj[15];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    for (int i=1; i<=12; i++) {
        int a,b; cin>>a>>b;
        adj[a].pb(b); adj[b].pb(a);
    }
    vector<int> v;
    for (int i=1; i<=12; i++) {
        if (sz(adj[i]) == 1 && sz(adj[adj[i][0]]) == 3) {
            v.pb(adj[i][0]);
        }
    }
    assert(sz(v) == 2);

    for (int i=0; i<2; i++) {
        queue<pi> q;
        q.push(pi(v[i], 0));
        vector<bool> chk(15, 0);
        chk[v[i]] = 1;
        int mx = 0;
        while (sz(q)) {
            auto [cur, lv] = q.front(); q.pop();
            mx = max(mx, lv);
            for (auto &nxt : adj[cur]) {
                if (!chk[nxt]) {
                    chk[nxt] = 1;
                    q.push(pi(nxt, lv+1));
                }
            }
        }
        if (mx == 5) {
            cout<<v[i]<<'\n';
            return 0;
        }
    }
    assert(0);
    return 0;
}