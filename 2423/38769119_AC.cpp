// #pragma GCC optimize("Ofast")
// #pragma GCC target("sse,sse2,sse3,ssse3,sse4,avx,avx2")
#include<bits/stdc++.h>
// #include<ext/pb_ds/assoc_container.hpp>
// #include<ext/pb_ds/tree_policy.hpp>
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













char grid[505][505];

vector<tuple<int, int, int>> adj[505][505];

int dist[505][505];





signed main() {
#ifdef LOCAL
    freopen("debug.txt", "w", stderr);
    freopen("output.txt", "w", stdout);
#endif
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout << fixed << setprecision(20);






    int n, m;
    cin >> n >> m;
    for (int i = 0; i < n; i++) {
        cin >> grid[i];
    }

    // (0,0) ~ (n,m)

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            // (i,j) to (i+1, j+1)
            if (grid[i][j] == '\\') {
                adj[i][j].emplace_back(i + 1, j + 1, 0);
                adj[i][j + 1].emplace_back(i + 1, j, 1);

                adj[i + 1][j + 1].emplace_back(i, j, 0);
                adj[i + 1][j].emplace_back(i, j + 1, 1);

            }
            // (i,j+1) to (i+1, j)
            else {
                adj[i][j + 1].emplace_back(i + 1, j, 0);
                adj[i][j].emplace_back(i + 1, j + 1, 1);

                adj[i + 1][j].emplace_back(i, j + 1, 0);
                adj[i + 1][j + 1].emplace_back(i, j, 1);
            }
        }
    }


    using t3 = tuple<int, int, int>;

    priority_queue<t3, vector<t3>, greater<t3>> pq;


    memset(dist, 0x3f, sizeof(dist));

    dist[0][0] = 0;

    pq.emplace(0, 0, 0);

    while (sz(pq)) {

        auto [d, x, y] = pq.top(); pq.pop();

        if (dist[x][y] != d) {
            continue;
        }

        for (auto [nx, ny, nd] : adj[x][y]) {
            if (dist[nx][ny] > dist[x][y] + nd) {
                dist[nx][ny] = dist[x][y] + nd;
                pq.emplace(dist[nx][ny], nx, ny);
            }
        }
    }


    int res = dist[n][m];

    if (res == inf) {
        cout << "NO SOLUTION" << '\n';
    }
    else {
        cout << res << '\n';
    }













    return 0;
}