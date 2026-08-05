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















int dp1[100100];
int dp2[100100];
int par[100100];
vector<int> adj[100100];



void dfs(int cur) {
    dp1[cur] = 1;
    for (auto nxt : adj[cur]) {
        if (nxt != par[cur]) {
            par[nxt] = cur;
            dfs(nxt);
            dp1[cur] = max(dp1[cur], dp1[nxt] + 1);
        }
    }
}



void dfs2(int cur) {

    for (auto nxt : adj[cur]) {
        if (nxt != par[cur]) {
            dp2[nxt] = dp2[cur] + 1;
        }
    }

    int pf = minf;

    for (auto nxt : adj[cur]) {
        if (nxt != par[cur]) {
            dp2[nxt] = max(dp2[nxt], pf + 1);
            pf = max(pf, dp1[nxt]);
        }
    }

    int sf = minf;

    for (auto it = adj[cur].rbegin(); it != adj[cur].rend(); it++) {
        int nxt = *it;
        if (nxt != par[cur]) {
            dp2[nxt] = max(dp2[nxt], sf + 1);
            sf = max(sf, dp1[nxt]);
        }
    }

    for (auto nxt : adj[cur]) {
        if (nxt != par[cur]) {
            dfs2(nxt);
        }
    }
}




signed main() {
#ifdef LOCAL
    freopen("debug.txt", "w", stderr);
    freopen("output.txt", "w", stdout);
#endif
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout << fixed << setprecision(20);




    int n; cin >> n;
    for (int i = 1; i < n; i++) {
        int a, b; cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    dfs(1);
    dfs2(1);


    int res = 0;


    for (int i = 1; i <= n; i++) {
        if (sz(adj[i]) < 3) {
            continue;
        }

        vector<int> v;
        for (auto nxt : adj[i]) {
            if (nxt != par[i]) {
                v.push_back(dp1[nxt]);
            }
        }

        v.push_back(dp2[i]);

        sort(all(v), greater<int>());

        res = max(res, v[0] + v[1] + v[2] + 1);
    }



    cout << res << '\n';
















    return 0;
}