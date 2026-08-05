#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;


vector<int> adj[55];
int l[55], r[55];
bool vis[55];

bool dfs(int cur) {
    vis[cur] = 1;
    for (auto nxt : adj[cur]) {
        if (r[nxt] == 0 || (!vis[r[nxt]] && dfs(r[nxt]))) {
            l[cur] = nxt;
            r[nxt] = cur;
            return 1;
        }
    }
    return 0;
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n,k; cin>>n>>k;

    for (int i=1; i<=n; i++) {
        int a; cin>>a;
        for (int j=a; j<=n; j+=k) {
            adj[i].push_back(j);
        }
    }

    int match = 0;

    for (int i=1; i<=n; i++) {
        if (!l[i]) {
            memset(vis, 0, sizeof(vis));
            if (dfs(i)) ++match;
        }
    }

    cout<<(match == n)<<'\n';


    return 0;
}