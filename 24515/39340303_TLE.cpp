// #pragma GCC optimize("Ofast")
// #pragma GCC target("sse,sse2,sse3,ssse3,sse4,avx,avx2")
#include<bits/stdc++.h>
// #include<ext/pb_ds/assoc_container.hpp>
// #include<ext/pb_ds/tree_policy.hpp>
// #include<ext/rope>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

#ifdef LOCAL
ostream &operator<<(ostream &os, pair<auto, auto> p) {
    return os << '(' << p.first << ' ' << p.second << ')';
}
ostream &operator<<(ostream &os, tuple<auto, auto, auto> t) {
    return os << '(' << get<0>(t) << ' ' << get<1>(t) << ' ' << get<2>(t) << ')';
}
ostream &operator<<(ostream &os, tuple<auto, auto, auto, auto> t) {
    return os << '(' << get<0>(t) << ' ' << get<1>(t) << ' ' << get<2>(t) << ' ' << get<3>(t) << ')';
}
ostream &operator<<(ostream &os, tuple<auto, auto, auto, auto, auto> t) {
    return os << '(' << get<0>(t) << ' ' << get<1>(t) << ' ' << get<2>(t) << ' ' << get<3>(t) << ' ' << get<4>(t) << ')';
}
template<typename C, typename T = typename enable_if<!is_same<C, string>::value, typename C::value_type>::type>
ostream &operator<<(ostream &os, C container) {
    os << '[';
    bool flag = false;
    for (auto x : container) {
        if (flag) {
            os << ' ';
        }
        flag = true;
        os << x;
    }
    return os << ']';
}
void debug_out() { cerr << endl; }
template<typename Head, typename... Tail>
void debug_out(Head H, Tail... T) {
    cerr << H;
    if (sizeof...(T)) {
        cerr << ", ";
    }
    debug_out(T...);
}
#define debug(...) cerr << #__VA_ARGS__ << " = ", debug_out(__VA_ARGS__)
#else
#define debug(...) 0xF
#endif








struct FLOW {
    struct Edge {
        int nxt, cap, ridx;
        Edge(int nxt, int cap, int ridx) : nxt(nxt), cap(cap), ridx(ridx) {}
    };

    int src, snk;
    vector<int> lv, work;
    vector<vector<Edge>> adj;
    vector<int> que;

    FLOW(int n) : lv(n + 5), work(n + 5), adj(n + 5) {}

    FLOW(int n, int src, int snk) : src(src), snk(snk), lv(n + 5), work(n + 5), adj(n + 5) {}

    void addedge(int st, int en, int cap) {
        adj[st].emplace_back(en, cap, sz(adj[en]));
        adj[en].emplace_back(st, 0, sz(adj[st]) - 1);

        // adj[st].emplace_back(en, cap, sz(adj[en]));
        // adj[en].emplace_back(st, cap, sz(adj[st]) - 1);
    }

    bool bfs() {
        fill(all(lv), -1);
        que.clear();
        que.push_back(src);
        lv[src] = 0;

        for (int top = 0; top < sz(que); top++) {
            int cur = que[top];
            for (auto &[nxt, cap, ridx] : adj[cur]) {
                if (lv[nxt] != -1 || cap == 0) {
                    continue;
                }
                lv[nxt] = lv[cur] + 1;
                que.push_back(nxt);
            }
        }

        return lv[snk] != -1;
    }

    int dfs(int cur, int flow) {
        if (cur == snk) {
            return flow;
        }
        for (int &i = work[cur]; i < sz(adj[cur]); i++) {
            auto &[nxt, cap, ridx] = adj[cur][i];
            if (lv[nxt] != lv[cur] + 1 || cap == 0) {
                continue;
            }
            int &rcap = adj[nxt][ridx].cap;
            int ret = dfs(nxt, min(flow, cap));
            if (ret) {
                cap -= ret;
                rcap += ret;
                return ret;
            }
        }
        return 0;
    }

    int solve() {
        int ret = 0;
        while (bfs()) {
            fill(all(work), 0);
            for (int flow = dfs(src, inf); flow; flow = dfs(src, inf)) {
                ret += flow;
            }
        }
        return ret;
    }
};





const int dx[] = { -1,0,0,1 }, dy[] = { 0,-1,1,0 };


int n;

char A[1010][1010];
int par[1010 * 1010];
int zmrl[1010 * 1010];
bool vis[1010 * 1010];


int Find(int x) {
    if (par[x] == -1) {
        return x;
    }
    return par[x] = Find(par[x]);
}

void Union(int x, int y) {
    x = Find(x), y = Find(y);
    if (x != y) {
        par[x] = y;
        zmrl[y] += zmrl[x];
        debug(zmrl[y]);
    }
}


inline int xy2idx(int x, int y) {
    return x * n + y;
}


signed main() {
#ifdef LOCAL
    freopen("debug.txt", "w", stderr);
    freopen("output.txt", "w", stdout);
#endif
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout << fixed << setprecision(20);




    memset(par, -1, sizeof(par));

    cin >> n;
    for (int i = 0; i < n; i++) {
        cin >> A[i];
    }

    fill(&zmrl[0], &zmrl[0] + 1010 * 1010, 1);

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            debug(i, j);
            // zmrl[xy2idx(i, j)] = 1;
            if (A[i][j] != '.') {
                for (int d = 0; d < 4; d++) {
                    int nx = i + dx[d], ny = j + dy[d];
                    if (nx >= 0 && nx < n && ny >= 0 && ny < n && A[nx][ny] == A[i][j]) {
                        Union(xy2idx(i, j), xy2idx(nx, ny));
                    }
                }
            }
        }
    }

    debug("HI");

    FLOW flow(2 * n * n + 10);

    bool ck = false;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (A[i][j] == '.') {
                if (ck == false) {
                    ck = true;
                    flow.src = Find(xy2idx(i, j)) * 2;
                }
                else {
                    flow.snk = Find(xy2idx(i, j)) * 2 + 1;
                }
            }

            for (int d = 0; d < 4; d++) {
                int nx = i + dx[d], ny = j + dy[d];

                if (nx >= 0 && nx < n && ny >= 0 && ny < n && A[nx][ny] != A[i][j]) {
                    int a = Find(xy2idx(i, j));
                    int b = Find(xy2idx(nx, ny));

                    flow.addedge(a * 2 + 1, b * 2, inf);
                    flow.addedge(b * 2 + 1, a * 2, inf);
                }
            }
        }
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            int f = Find(xy2idx(i, j));
            if (vis[f]) {
                continue;
            }
            vis[f] = true;

            if (A[i][j] == '.') {
                flow.addedge(f * 2, f * 2 + 1, inf);
            }
            else {
                debug(i, j, zmrl[f]);
                flow.addedge(f * 2, f * 2 + 1, zmrl[f]);
            }
        }
    }








    cout << flow.solve() << '\n';













    return 0;
}