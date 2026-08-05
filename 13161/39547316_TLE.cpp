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
    vector<int> vis;

    FLOW(int n, int src, int snk) : src(src), snk(snk), lv(n + 5), work(n + 5), adj(n + 5), vis(n + 5) {}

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

    void dfs(int cur) {
        vis[cur] = 1;
        for (auto &[nxt, cap, ridx] : adj[cur]) {
            if (vis[nxt] == 0 && cap > 0) {
                dfs(nxt);
            }
        }
    }
};








signed main() {
#ifdef LOCAL
    freopen("debug.txt", "w", stderr);
    freopen("output.txt", "w", stdout);
#endif
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout << fixed << setprecision(20);






    int n; cin >> n;

    FLOW flow(n + 1, 0, n + 1);


    for (int i = 1; i <= n; i++) {
        int a; cin >> a;
        if (a == 1) {
            flow.addedge(flow.src, i, inf);
        }
        else if (a == 2) {
            flow.addedge(i, flow.snk, inf);
        }
    }


    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            int a; cin >> a;
            flow.addedge(i, j, a);
        }
    }

    cout << flow.solve() << '\n';

    flow.dfs(flow.src);

    vector<int> a, b;

    for (int i = 1; i <= n; i++) {
        if (flow.vis[i] == 1) {
            a.push_back(i);
        }
        else {
            b.push_back(i);
        }
    }

    for (auto x : a) {
        cout << x << ' ';
    }

    cout << '\n';

    for (auto x : b) {
        cout << x << ' ';
    }

    cout << '\n';

















    return 0;
}