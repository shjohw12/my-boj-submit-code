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
















vector<pi> adj[100100];
int dist[100100];
int lv[100100];
int par[20][100100];


void dfs(int cur) {
    for (auto [nxt, w] : adj[cur]) {
        if (nxt != par[0][cur]) {
            par[0][nxt] = cur;
            dist[nxt] = dist[cur] + w;
            lv[nxt] = lv[cur] + 1;
            dfs(nxt);
        }
    }
}


int getlca(int x, int y) {
    if (lv[x] < lv[y]) {
        swap(x, y);
    }

    int d = lv[x] - lv[y];

    for (int i = 19; i >= 0; i--) {
        if (d >> i & 1) {
            x = par[i][x];
        }
    }

    if (x == y) {
        return x;
    }

    for (int i = 19; i >= 0; i--) {
        if (par[i][x] != par[i][y]) {
            x = par[i][x], y = par[i][y];
        }
    }

    return par[0][x];
}


int getdist(int x, int y) {
    int lca = getlca(x, y);
    return dist[x] + dist[y] - 2 * dist[lca];
}


int kth_par(int x, int k) {
    for (int i = 19; i >= 0; i--) {
        if (k >> i & 1) {
            x = par[i][x];
        }
    }

    return x;
}



signed main() {
#ifdef LOCAL
    freopen("debug.txt", "w", stderr);
    freopen("output.txt", "w", stdout);
#endif
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout << fixed << setprecision(20);






    int n, Q; cin >> n >> Q;
    for (int i = 1; i < n; i++) {
        int a, b, c; cin >> a >> b >> c;
        adj[a].emplace_back(b, c);
        adj[b].emplace_back(a, c);
    }

    dfs(1);

    for (int i = 1; i < 20; i++) {
        for (int j = 1; j <= n; j++) {
            par[i][j] = par[i - 1][par[i - 1][j]];
        }
    }


    while (Q--) {
        int a, b; cin >> a >> b;

        int lca = getlca(a, b);

        int dif = lv[a] - lv[lca];

        int res = -1;

        for (int le = 0, ri = dif; le <= ri;) {
            int mid = (le + ri) / 2;

            int p = kth_par(a, mid);

            int adist = getdist(a, p);
            int bdist = getdist(b, p);

            if (adist < bdist) {
                le = mid + 1;
            }
            else if (adist > bdist) {
                ri = mid - 1;
            }
            else {
                res = p;
                break;
            }
        }

        dif = lv[b] - lv[lca];

        for (int le = 0, ri = dif; le <= ri;) {
            int mid = (le + ri) / 2;

            int p = kth_par(b, mid);

            int adist = getdist(a, p);
            int bdist = getdist(b, p);

            if (adist < bdist) {
                le = mid + 1;
            }
            else if (adist > bdist) {
                ri = mid - 1;
            }
            else {
                res = p;
                break;
            }
        }

        cout << res << '\n';
    }

















    return 0;
}