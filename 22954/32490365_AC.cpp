#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;


const int N = 100100;

struct Edge {
    int nxt, ridx;
    bool used;
};

vector<Edge> adj[100100];
int num;
int in[N + 5], low[N + 5];

bool vis[100100];

bool iscut[100100];

vector<int> v;

void dfs(int cur, int p = -1) {
    vis[cur] = 1;
    v.push_back(cur);

    low[cur] = in[cur] = ++num;

    int chd = 0;
    bool flag = 0;

    for (auto [nxt, ridx, used] : adj[cur]) {
        if (used) continue;
        used = adj[nxt][ridx].used = true;

        if (nxt == p || in[cur] < in[nxt]) continue;

        if (!in[nxt]) {
            ++chd;
            dfs(nxt, cur);
            low[cur] = min(low[cur], low[nxt]);

            // bcc
            if (in[cur] <= low[nxt]) flag = 1;
        }
        else {
            low[cur] = min(low[cur], in[nxt]);
        }
    }


    // cut
    if (flag || (p == -1 && chd >= 2)) {
        iscut[cur] = true;
    }
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n, m; cin >> n >> m;
    if (n <= 2) {
        cout << -1 << '\n';
        return 0;
    }

    vector<pi> edge(m);

    for (auto &[a, b] : edge) {
        cin >> a >> b;
        adj[a].push_back({ b,sz(adj[b]),false });
        adj[b].push_back({ a,sz(adj[a]) - 1,false });
    }

    vector<vector<int>> com;

    for (int i = 1; i <= n; i++) {
        if (vis[i]) continue;
        if (sz(com) == 2) {
            cout << -1 << '\n';
            return 0;
        }
        v.clear();
        dfs(i);
        com.push_back(v);
    }

    vector<int> par(n + 5, -1);

    function<int(int)> Find = [&](int x) {
        return par[x] == -1 ? x : par[x] = Find(par[x]);
    };


    if (sz(com) == 2) {
        if (sz(com[0]) == sz(com[1])) {
            cout << -1 << '\n';
            return 0;
        }

        vector<vector<int>> e(2);

        vector<int> inv(n + 5);
        for (auto i : com[1]) {
            inv[i] = 1;
        }

        for (int i = 0; i < m; i++) {
            auto [a, b] = edge[i];
            a = Find(a), b = Find(b);
            if (a == b) continue;
            par[a] = b;
            if (inv[a] == 0) e[0].push_back(i + 1);
            else e[1].push_back(i + 1);
        }

        cout << sz(com[0]) << ' ' << sz(com[1]) << '\n';
        for (auto i : com[0]) cout << i << ' '; cout << '\n';
        for (auto i : e[0]) cout << i << ' '; cout << '\n';

        for (auto i : com[1]) cout << i << ' '; cout << '\n';
        for (auto i : e[1]) cout << i << ' '; cout << '\n';
    }
    else {

        int cycle = -1;

        for (int i = 1; i <= n; i++) {
            if (!iscut[i]) {
                cycle = i;
                break;
            }
        }

        assert(~cycle);


        cout << 1 << ' ' << n - 1 << '\n';
        cout << cycle << '\n' << '\n';

        for (int i = 1; i <= n; i++) {
            if (i == cycle) continue;
            cout << i << ' ';
        }
        cout << '\n';

        for (int i = 0; i < m; i++) {
            auto [a, b] = edge[i];
            if (a == cycle || b == cycle) continue;
            a = Find(a), b = Find(b);
            if (a == b) continue;
            par[a] = b;
            cout << i + 1 << ' ';
        }
        cout << '\n';
    }




    return 0;
}