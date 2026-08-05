#include<bits/stdc++.h>
// #define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

using ti = tuple<int, int, bool>;

// <nxt, rev, used>
vector<ti> adj[1010];
int work[1010];

void dfs(int cur) {
    for (int &i = work[cur]; i < sz(adj[cur]); i++) {
        if (get<2>(adj[cur][i])) continue;
        get<2>(adj[cur][i]) = 1;
        get<2>(adj[get<0>(adj[cur][i])][get<1>(adj[cur][i])]) = 1;
        dfs(get<0>(adj[cur][i]));
    }
    cout << cur << ' ';
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n; cin >> n;
    vector<vector<int>> A(n + 5, vector<int>(n + 5));

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) cin >> A[i][j];
    }

    vector<int> deg(n + 5);

    for (int i = 1; i <= n; i++) {
        for (int j = i + 1; j <= n; j++) {
            deg[i] += A[i][j], deg[j] += A[i][j];
            for (int tt = A[i][j]; tt; tt--) {
                adj[i].push_back(ti(j, sz(adj[j]), 0));
                adj[j].push_back(ti(i, sz(adj[i]) - 1, 0));
            }
        }
    }

    for (int i = 1; i <= n; i++) {
        if (deg[i] & 1) {
            cout << -1 << '\n';
            return 0;
        }
    }

    dfs(1);
    cout << '\n';

    return 0;
}