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





















signed main() {
#ifdef LOCAL
    freopen("debug.txt", "w", stderr);
    freopen("output.txt", "w", stdout);
#endif
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout << fixed << setprecision(20);






    int n; cin >> n;
    vector<vector<int>> v(n);
    vector<vector<int>> inv(n);

    for (int i = 0; i < n; i++) {
        v[i].resize(n);
        inv[i].resize(n);
        for (int j = 0; j < n; j++) {
            cin >> v[i][j];
            --v[i][j];
            inv[i][v[i][j]] = j;
        }
    }

    vector<vector<int>> adj(n * n);


    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            int x = v[i][j];
            int y = inv[x][x];

            int cur = i * n + j;
            int nxt = x * n + y;
            adj[cur].push_back(nxt);
        }
    }

    for (int i = 0; i < n; i++) {
        int j = inv[i][i];
        while (j > 0) {
            int cur = i * n + j;
            int nxt = i * n + j - 1;
            adj[cur].push_back(nxt);
            --j;
        }
    }


    vector<vector<int>> gogo(n, vector<int>(n));

    for (int i = 0; i < n; i++) {
        int x = inv[i][i];
        int root = i * n + x;

        vector<int> que(1, root);
        vector<int> vis(n * n);
        vis[root] = 1;

        for (int top = 0; top < sz(que); top++) {
            int cur = que[top];
            if (i == 2) {
                debug(cur);
            }
            int x = cur / n;
            int y = cur % n;

            gogo[i][v[x][y]] = 1;

            for (auto nxt : adj[cur]) {
                if (vis[nxt] == 0) {
                    que.push_back(nxt);
                    vis[nxt] = 1;
                }
            }
        }
    }

    debug(gogo[2][1]);

    for (int i = 0; i < n; i++) {
        int j = inv[i][i];
        --j;

        int res = i;

        while (j > 0) {
            int val = v[i][j];
            if (gogo[val][i] == 1) {
                res = val;
            }
            --j;
        }

        cout << res + 1 << '\n';
    }


























    return 0;
}