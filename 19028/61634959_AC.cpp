#include<bits/stdc++.h>

#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 1e18;

int par[100100];
int num[100100];

int Find(int x) {
    if (par[x] == -1) {
        return x;
    }
    par[x] = Find(par[x]);
    return par[x];
}

bool Union(int x, int y) {
    x = Find(x), y = Find(y);
    if (x != y) {
        par[x] = y;
        num[y] += num[x];
        return true;
    }
    return false;
}

array<int, 2> edge[300300];

struct scc {
    vector<int> adj[100100];
    vector<int> rev[100100];
    bool vis[100100];
    vector<int> post;
    int sccnum[100100];
    int num;

    vector<int> v;

    void init() {
        for (auto x: v) {
            adj[x].clear();
            rev[x].clear();
        }
        v.clear();
        post.clear();
        num = 0;
    }

    void add_edge(int x, int y) {
        v.push_back(x);
        v.push_back(y);
        adj[x].push_back(y);
        rev[y].push_back(x);
    }

    void rev_dfs(int cur) {
        vis[cur] = true;
        for (auto nxt: rev[cur]) {
            if (!vis[nxt]) {
                rev_dfs(nxt);
            }
        }
        post.push_back(cur);
    }

    void dfs(int cur) {
        vis[cur] = false;
        sccnum[cur] = num;
        for (auto nxt: adj[cur]) {
            if (vis[nxt]) {
                dfs(nxt);
            }
        }
    }

    void getscc() {
        for (auto x: v) {
            if (!vis[x]) {
                rev_dfs(x);
            }
        }
        reverse(all(post));
        for (auto x: post) {
            if (vis[x]) {
                ++num;
                dfs(x);
            }
        }
    }
} scc;

long long res = 0;

long long f(long long n) {
    return n * (n + 1) / 2;
}

int Q;

// 안 합쳐지는 것 처리를 위해 (0, Q-1)이 아닌 (0,Q) 호출
void solve(int st, int en, vector<int> &live) {
    if (st == en) {
        // st번 쿼리 시점에 합쳐짐
        for (auto x: live) {
            int u = edge[x][0];
            int v = edge[x][1];
            u = Find(u);
            v = Find(v);
            res -= f(num[u]);
            res -= f(num[v]);
            bool fl = Union(u, v);
            res += f(num[v]);
            if (!fl) {
                res += f(num[v]);
            }
        }
        // answer
        if (st < Q) {
            cout << res << '\n';
        }
        return;
    }

    int mid = (st + en) / 2;

    scc.init();

    for (auto x: live) {
        if (x <= mid) {
            auto [u, v] = edge[x];
            u = Find(u), v = Find(v);
            scc.add_edge(u, v);
        }
    }

    scc.getscc();

    vector<int> L, R;

    for (auto x: live) {
        if (x <= mid) {
            auto [u, v] = edge[x];
            u = Find(u), v = Find(v);
            if (scc.sccnum[u] == scc.sccnum[v]) {
                L.push_back(x);
            } else {
                R.push_back(x);
            }
        } else {
            R.push_back(x);
        }
    }

    solve(st, mid, L);
    solve(mid + 1, en, R);
}

signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n;
    cin >> n >> Q;

    memset(par, -1, sizeof(par));
    fill(num, num + 100100, 1);

    for (int i = 0; i < Q; i++) {
        cin >> edge[i][0] >> edge[i][1];
        --edge[i][0];
        --edge[i][1];
    }

    vector<int> iv(Q);
    iota(all(iv), 0);

    solve(0, Q, iv);


    return 0;
}