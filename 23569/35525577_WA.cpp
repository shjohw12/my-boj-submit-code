#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;



bool exist[1010][1010];
vector<int> adj[1010];
int color[1010];

int id = 0;

int zmrl[1010];

vector<int> v[2];


bool dfs(int cur) {
    v[color[cur]].push_back(cur);
    for (auto nxt : adj[cur]) {
        if (color[nxt] == -1) {
            color[nxt] = color[cur] ^ 1;
            bool ret = dfs(nxt);
            if (ret == false) {
                return false;
            }
        }
        else if (color[cur] == color[nxt]) {
            return false;
        }
    }
    return true;
}



signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0);



    int n, m; cin >> n >> m;
    while (m--) {
        int a, b; cin >> a >> b;
        if (a > b) {
            swap(a, b);
        }
        exist[a][b] = true;
    }

    for (int i = 1; i <= n; i++) {
        for (int j = i + 1; j <= n; j++) {
            if (exist[i][j] == false) {
                adj[i].push_back(j);
                adj[j].push_back(i);
            }
        }
    }

    memset(color, -1, sizeof(color));

    for (int i = 1; i <= n; i++) {
        if (color[i] == -1) {
            v[0].clear();
            v[1].clear();
            color[i] = 0;
            bool ret = dfs(i);
            if (ret == false) {
                cout << -1 << '\n';
                return 0;
            }
            if (sz(v[0])) {
                ++id;
                zmrl[id] = sz(v[0]);
            }
            if (sz(v[1])) {
                ++id;
                zmrl[id] = sz(v[1]);
            }
        }
    }


    // 0 ~ n
    vector<int> dp(1010);
    dp[0] = true;

    for (int i = 1; i <= id; i++) {
        auto dp_nxt = dp;
        for (int j = 0; j <= n; j++) {
            if (dp[j]) {
                if (j + zmrl[i] <= n) {
                    dp_nxt[j + zmrl[i]] = true;
                }
            }
        }
        swap(dp, dp_nxt);
    }

    int res = inf;
    for (int j = 0; j <= n; j++) {
        if (dp[j]) {
            res = min(res, abs(n - 2 * j));
        }
    }

    cout << res << '\n';





    return 0;
}