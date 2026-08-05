#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;



int dp1[100100][25];
int dp2[100100][25];

vector<int> adj[100100];


void dfs(int cur, int p = -1) {

    for (int j = 0; j <= 20; j++) {
        dp1[cur][j] = 1;
    }

    for (auto nxt : adj[cur]) {
        if (nxt == p) {
            continue;
        }
        dfs(nxt, cur);

        for (int j = 0; j < 20; j++) {
            dp1[cur][j + 1] += dp1[nxt][j];
        }
    }
}


void dfs2(int cur, int p = -1) {
    if (p == -1) {
        for (int j = 0; j <= 20; j++) {
            dp2[cur][j] = dp1[cur][j];
        }
    }


    for (auto nxt : adj[cur]) {
        if (nxt == p) {
            continue;
        }

        dp2[nxt][0] = dp1[nxt][0];

        for (int j = 1; j <= 20; j++) {
            dp2[nxt][j] = dp1[nxt][j] + dp2[cur][j - 1];

            if (j >= 2) {
                dp2[nxt][j] -= dp1[nxt][j - 2];
            }
        }


        dfs2(nxt, cur);
    }

}



signed main() {
    ios::sync_with_stdio(0); cin.tie(0);




    int n, K; cin >> n >> K;
    for (int i = 1; i < n; i++) {
        int a, b; cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    dfs(1);
    dfs2(1);

    int res = 0;

    for (int i = 1; i <= n; i++) {
        res = max(res, dp2[i][K]);
    }

    cout << res << '\n';





    return 0;
}