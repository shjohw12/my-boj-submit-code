#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;





signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n,m; cin>>n>>m;

    vector<int> in(n), low(n);
    int num = 0;
    vector<vector<int>> adj(n);
    vector<pi> edge;

    while (m--) {
        int a,b; cin>>a>>b;
        --a, --b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    vector<pi> bridge;

    function<void(int,int)> dfs = [&](int cur, int p) {
        low[cur] = in[cur] = ++num;

        for (auto nxt : adj[cur]) {
            if (nxt == p || in[cur] < in[nxt]) continue;

            if (!in[nxt]) {
                dfs(nxt, cur);
                low[cur] = min(low[cur], low[nxt]);


                if (in[cur] < low[nxt]) {
                    bridge.push_back(pi(cur, nxt));
                }
            }
            else {
                low[cur] = min(low[cur], in[nxt]);
            }
        }
    };

    dfs(0, -1);

    cout<<sz(bridge)<<'\n';
    for (auto &[i,j] : bridge) {
        if (i > j) swap(i, j);
    }
    sort(all(bridge));
    for (auto [i,j] : bridge) {
        cout<<i+1<<' '<<j+1<<'\n';
    }

    return 0;
}