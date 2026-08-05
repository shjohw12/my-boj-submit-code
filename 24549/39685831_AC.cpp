// #pragma GCC optimize("Ofast")
// #pragma GCC target("sse,sse2,sse3,ssse3,sse4,avx,avx2")
#include<bits/stdc++.h>
// #include<ext/pb_ds/assoc_container.hpp>
// #include<ext/pb_ds/tree_policy.hpp>
// #include<ext/rope>
#define forn(i, n) for (int i = 0; i < (int)(n); ++i)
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













int n, m;
bool sold[303][303];

const int dx[] = { 2,2,3,3,-3,-3,-2,-2 };
const int dy[] = { -3,3,-2,2,-2,2,-3,3 };


int xy2idx(int x, int y) {
    return x * m + y;
}

bool block(int x, int y) {
    if (x < n - 1 && sold[x + 1][y]) {
        return true;
    }
    if (y > 0 && sold[x][y - 1]) {
        return true;
    }
    if (y < m - 1 && sold[x][y + 1]) {
        return true;
    }
    for (int d = 0; d < 8; d++) {
        int nx = x + dx[d], ny = y + dy[d];
        if (nx >= 0 && nx < n && ny >= 0 && ny < m && sold[nx][ny]) {
            return true;
        }
    }
    return false;
}

const int MN = 303 * 303;


// struct vertex_cover
// {

//     int N, M;
//     vector<int> g[MN];

//     bool vst[MN];
//     int xy[MN], yx[MN];
//     bool dfs(int x)
//     {
//         if (vst[x])
//             return false;
//         vst[x] = 1;
//         for (auto &y : g[x])
//         {
//             if (yx[y] == -1 || dfs(yx[y]))
//             {
//                 yx[y] = x;
//                 xy[x] = y;
//                 return true;
//             }
//         }
//         return false;
//     }
//     bool altX[MN], altY[MN];
//     void altpath(int x)
//     {
//         if (altX[x])
//             return;
//         altX[x] = 1;
//         for (auto &y : g[x])
//         {
//             if (xy[x] != y && yx[y] != -1)
//             {
//                 altY[y] = 1;
//                 altpath(yx[y]);
//             }
//         }
//     }
//     int matching()
//     {
//         memset(xy, -1, sizeof xy);
//         memset(yx, -1, sizeof yx);
//         int ret = 0;
//         for (int x = 0; x < N; ++x)
//         {
//             memset(vst, 0, sizeof vst);
//             ret += dfs(x);
//         }
//         return ret;
//     }

//     void altpathing()
//     {
//         forn(x, N) if (xy[x] == -1)
//             altpath(x);
//     }
//     bool is_coverX(int x) { return !altX[x]; }
//     bool is_coverY(int y) { return altY[y]; }
// };




struct MATCH {
    int n, m;
    vector<int> A, B, lv, work;
    vector<vector<int>> adj;
    vector<int> que;

    MATCH(int n, int m) : n(n), m(m), A(n + 5), B(m + 5), lv(n + 5), work(n + 5), adj(n + 5) {}

    void addedge(int st, int en) {
        adj[st].push_back(en);
    }

    bool bfs() {
        fill(all(lv), -1);
        que.clear();
        for (int i = 0; i < n; i++) {
            if (A[i] == -1) {
                lv[i] = 0;
                que.push_back(i);
            }
        }
        bool ret = false;
        for (int top = 0; top < sz(que); top++) {
            int cur = que[top];
            for (auto nxt : adj[cur]) {
                if (B[nxt] == -1) {
                    ret = true;
                }
                else if (lv[B[nxt]] == -1) {
                    lv[B[nxt]] = lv[cur] + 1;
                    que.push_back(B[nxt]);
                }
            }
        }
        return ret;
    }

    bool dfs(int cur) {
        for (int &i = work[cur]; i < sz(adj[cur]); i++) {
            int nxt = adj[cur][i];
            if (B[nxt] == -1 || (lv[B[nxt]] == lv[cur] + 1 && dfs(B[nxt]))) {
                A[cur] = nxt;
                B[nxt] = cur;
                return true;
            }
        }
        return false;
    }

    int solve() {
        int ret = 0;
        fill(all(A), -1);
        fill(all(B), -1);
        while (bfs()) {
            fill(all(work), 0);
            for (int i = 0; i < n; i++) {
                if (A[i] == -1 && dfs(i)) {
                    ++ret;
                }
            }
        }
        return ret;
    }


    bool altX[MN], altY[MN];

    void altpath(int x)
    {
        if (altX[x])
            return;
        altX[x] = 1;
        for (auto &y : adj[x])
        {
            if (A[x] != y && B[y] != -1)
            {
                altY[y] = 1;
                altpath(B[y]);
                // altpath(yx[y]);
            }
        }
    }

    void altpathing()
    {
        forn(x, n) if (A[x] == -1)
            altpath(x);
    }
    bool is_coverX(int x) { return !altX[x]; }
    bool is_coverY(int y) { return altY[y]; }





};





signed main() {
#ifdef LOCAL
    freopen("debug.txt", "w", stderr);
    freopen("output.txt", "w", stdout);
#endif
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout << fixed << setprecision(20);






    int k; cin >> n >> m >> k;

    swap(n, m);

    while (k--) {
        int x, y; cin >> x >> y;
        --x, --y;
        tie(x, y) = pair(n - 1 - y, x);
        sold[x][y] = true;
    }

    MATCH match(n * m, n * m);
    // vertex_cover cover;
    memset(match.altX, 0, sizeof(match.altX));
    memset(match.altY, 0, sizeof(match.altY));
    // cover.N = cover.M = n * m;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (block(i, j) || sold[i][j] || (i + j) % 2 == 1) {
                continue;
            }
            debug(i, j);
            int cur = xy2idx(i, j);
            for (int d = 0; d < 8; d++) {
                int x = i + dx[d], y = j + dy[d];
                debug(x, y);
                assert(((x + y) % 2 + 2) % 2 == 1);
                // if (x >= 0 && x < n && y >= 0 && y < m) {
                //     debug(block(x, y));
                //     debug(sold[x][y]);
                // }
                if (x >= 0 && x < n && y >= 0 && y < m && block(x, y) == false && sold[x][y] == false) {
                    int nxt = xy2idx(x, y);
                    debug(nxt);
                    match.addedge(cur, nxt);
                    // cover.g[cur].push_back(nsxt);
                }
            }
        }
    }

    match.solve();
    match.altpathing();
    // cover.matching();
    // cover.altpathing();

    vector<pi> res;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (block(i, j) || sold[i][j]) {
                continue;
            }
            debug(i, j);
            int cur = xy2idx(i, j);
            if ((i + j) % 2 == 0) {
                if (match.is_coverX(cur) == false) {
                    res.emplace_back(i, j);
                }
            }
            else {
                if (match.is_coverY(cur) == false) {
                    res.emplace_back(i, j);
                }
            }
        }
    }







    cout << sz(res) << '\n';

    for (auto [x, y] : res) {
        debug(x, y);
        cout << y + 1 << ' ' << n - x << '\n';
    }


















    return 0;
}