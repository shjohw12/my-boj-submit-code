#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;



int C[200200];
int dp1[200200];
int dp2[200200];

vector<int> adj[200200];


void dfs(int cur, int p = -1) {
    if (C[cur] == 0) {
        dp1[cur] = 0;
    }
    for (auto nxt : adj[cur]) {
        if (nxt == p) {
            continue;
        }
        dfs(nxt, cur);
        dp1[cur] = min(dp1[cur], 1 + dp1[nxt]);
    }
}

void dfs2(int cur, int p = -1) {
    if (p == -1) {
        dp2[cur] = dp1[cur];
    }
    for (auto nxt : adj[cur]) {
        if (nxt == p) {
            continue;
        }
        dp2[nxt] = min(dp1[nxt], dp2[cur] + 1);
        dfs2(nxt, cur);
    }
}


signed main() {
    ios::sync_with_stdio(0); cin.tie(0);


    int n; cin >> n;
    for (int i = 1; i <= n; i++) {
        cin >> C[i];
    }

    for (int i = 1; i < n; i++) {
        int a, b; cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    memset(dp1, 0x3f, sizeof(dp1));
    memset(dp2, 0x3f, sizeof(dp2));

    dfs(1);
    dfs2(1);

    int res = 0;

    for (int i = 1; i <= n; i++) {
        if (C[i] == 1) {
            res = max(res, dp2[i]);
        }
    }

    cout << res << '\n';






    return 0;
}