#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;



int root[200200];
vector<pi> adj[200200];
int par[20][200200];
int mx[20][200200];
int lv[200200];

int Find(int x) {
    return root[x] == -1 ? x : root[x] = Find(root[x]);
}

bool Union(int x, int y, int w) {
    x = Find(x), y = Find(y);
    if (x == y) {
        return false;
    }
    root[x] = y;
    adj[x].push_back(pi(w, y));
    adj[y].push_back(pi(w, x));
    return true;
}

void dfs(int cur) {
    for (auto [w, nxt] : adj[cur]) {
        if (nxt == par[0][cur]) {
            continue;
        }
        par[0][nxt] = cur;
        mx[0][nxt] = w;
        lv[nxt] = lv[cur] + 1;
        dfs(nxt);
    }
}

int getmx(int x, int y) {
    if (lv[y] > lv[x]) {
        swap(x, y);
    }

    int d = lv[x] - lv[y];

    int ret = 0;

    for (int i = 19; i >= 0; i--) {
        if (d & (1 << i)) {
            ret = max(ret, mx[i][x]);
            x = par[i][x];
        }
    }

    if (x == y) {
        return ret;
    }

    for (int i = 19; i >= 0; i--) {
        if (par[i][x] != par[i][y]) {
            ret = max({ ret, mx[i][x], mx[i][y] });
            x = par[i][x], y = par[i][y];
        }
    }

    return max({ ret, mx[0][x], mx[0][y] });
}


signed main() {
    ios::sync_with_stdio(0); cin.tie(0);


    int n, m; cin >> n >> m;
    using ti = tuple<int, int, int>;
    vector<ti> edge(m);
    for (auto &[w, a, b] : edge) {
        cin >> a >> b >> w;
    }
    auto query = edge;

    sort(all(edge));

    int mn = 0;

    memset(root, -1, sizeof(root));

    for (auto [w, a, b] : edge) {
        if (Union(a, b, w)) {
            mn += w;
        }
    }


    dfs(1);
    for (int i = 1; i <= 19; i++) {
        for (int j = 1; j <= n; j++) {
            mx[i][j] = max(mx[i - 1][j], mx[i - 1][par[i - 1][j]]);
            par[i][j] = par[i - 1][par[i - 1][j]];
        }
    }


    for (auto [w, a, b] : query) {
        cout << mn + w - getmx(a, b) << '\n';
    }



    return 0;
}