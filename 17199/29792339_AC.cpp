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

    int n; cin>>n;
    vector<vector<int>> adj(n);
    for (int tt=n-1; tt; tt--) {
        int a,b; cin>>a>>b;
        --a, --b;
        adj[b].push_back(a);
    }

    vector<bool> vis(n);
    int cnt;


    function<void(int)> dfs = [&](int cur) {
        vis[cur] = 1;
        ++cnt;
        for (auto nxt : adj[cur]) {
            if (!vis[nxt]) dfs(nxt);
        }
    };

    for (int i=0; i<n; i++) {
        fill(all(vis), 0);
        cnt = 0;
        dfs(i);
        if (cnt == n) {
            cout<<i+1<<'\n';
            return 0;
        }
    }

    cout<<-1<<'\n';


    return 0;
}