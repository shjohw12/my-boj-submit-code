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













int adj[22][22];
int dp[1 << 18][18];
pi par[1 << 18][18];


bool ckmin(int &x, int y) {
    if (y < x) {
        x = y;
        return true;
    }
    return false;
}



signed main() {
#ifdef LOCAL
    freopen("debug.txt", "w", stderr);
    freopen("output.txt", "w", stdout);
#endif
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout << fixed << setprecision(20);


    memset(adj, 0x3f, sizeof(adj));
    memset(par, -1, sizeof(par));

    int n, m; cin >> n >> m;
    while (m--) {
        int a, b, c; cin >> a >> b >> c;
        --a, --b;
        adj[a][b] = c;
    }


    memset(dp, 0x3f, sizeof(dp));

    for (int i = 0; i < n - 1; i++) {
        if (adj[n - 1][i] > 0) {
            dp[1 << i][i] = adj[n - 1][i];
        }
    }

    // dp[0][n - 1] = 0;

    for (int bit = 1; bit < 1 << (n - 1); bit++) {

        for (int i = 0; i < n - 1; i++) {
            if (bit >> i & 1) {
                int prv_bit = bit ^ (1 << i);

                for (int j = 0; j < n - 1; j++) {
                    if (bit >> j & 1 && dp[prv_bit][j] != inf && adj[j][i] != inf) {
                        if (ckmin(dp[bit][i], max(dp[prv_bit][j], adj[j][i]))) {
                            par[bit][i] = pi(prv_bit, j);
                        }

                    }
                }


            }
        }

    }

    int allbit = (1 << (n - 1)) - 1;

    int cost = inf;
    int last = -1;

    for (int i = 0; i < n - 1; i++) {
        if (ckmin(cost, max(dp[allbit][i], adj[i][n - 1]))) {
            last = i;
        }
    }

    // assert(cost != inf);
    if (cost == inf) {
        cout << -1 << '\n';
        return 0;
    }

    cout << cost << '\n';

    vector<int> v;

    for (int bit = allbit, i = last;;) {
        v.push_back(i);

        auto [xx, yy] = par[bit][i];

        bit = xx, i = yy;
        if (i == -1) {
            break;
        }
    }

    v.push_back(n - 1);

    reverse(all(v));

    for (auto x : v) {
        cout << x + 1 << ' ';
    }
    cout << '\n';























    return 0;
}