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














vector<int> adj[205];
int par[205];
int lv[205];
int A[205];
int T[205];

void dfs(int cur) {
    for (auto nxt : adj[cur]) {
        if (nxt != par[cur]) {
            par[nxt] = cur;
            lv[nxt] = lv[cur] + 1;
            dfs(nxt);
        }
    }
}


int getlca(int x, int y) {
    if (lv[x] < lv[y]) {
        swap(x, y);
    }
    while (lv[y] < lv[x]) {
        x = par[x];
    }
    while (x != y) {
        x = par[x], y = par[y];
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






    int n, m; cin >> n >> m;
    if (n > 200) {
        return 0;
    }

    for (int i = 1; i < n; i++) {
        int a, b; cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    for (int i = 1; i <= n; i++) {
        cin >> A[i] >> T[i];
    }

    dfs(1);


    int res = minf;

    for (int i = 1; i <= n; i++) {
        for (int j = i + 1; j <= n; j++) {
            // i to j
            vector<int> dp(m, -1e15);
            dp[0] = A[i];

            vector<int> v, u;
            int lca = getlca(i, j);

            int x = i;
            while (x != lca) {
                v.push_back(x);
                x = par[x];
            }
            x = j;
            while (x != lca) {
                u.push_back(x);
                x = par[x];
            }

            v.push_back(lca);
            reverse(all(u));
            v.insert(v.end(), all(u));


            for (auto vtx : v) {
                if (vtx == i) {
                    continue;
                }
                vector<int> dp_nxt(m);
                int mx = -1e15;
                for (int i = 0; i < m - 1; i++) {
                    dp_nxt[i + 1] = dp[i];
                    mx = max(mx, dp[i]);
                }
                mx = max(mx, dp[m - 1]);
                dp_nxt[0] = mx + A[vtx];
                swap(dp, dp_nxt);
            }



            res = max(res, dp[0]);
            if (dp[0] == 6) {
                debug(i, j);
            }
        }



    }








    cout << res << ' ' << 0 << '\n';













    return 0;
}