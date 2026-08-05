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
multiset<int> se[100100];
int bias[100100];


int mx = minf, mn = inf;


void dfs(int cur, int p = -1) {
    bool leaf = true;
    for (auto [nxt, w] : adj[cur]) {
        if (nxt != p) {
            leaf = false;
            dfs(nxt, cur);

            bias[nxt] += w;

            if (sz(se[cur]) && sz(se[nxt])) {
                int x = *se[cur].begin() + *se[nxt].begin() + bias[cur] + bias[nxt];
                mn = min(mn, x);
                x = *se[cur].rbegin() + *se[nxt].rbegin() + bias[cur] + bias[nxt];
                mx = max(mx, x);
            }

            if (sz(se[nxt]) < sz(se[cur])) {
                for (auto x : se[nxt]) {
                    se[cur].insert(x + bias[nxt] - bias[cur]);
                }
            }
            else {
                for (auto x : se[cur]) {
                    se[nxt].insert(x + bias[cur] - bias[nxt]);
                }

                swap(se[cur], se[nxt]);
                swap(bias[cur], bias[nxt]);
            }


        }
    }

    debug(cur, se[cur], bias[cur]);

    if (leaf) {
        se[cur].insert(0);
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

    if (n == 2) {
        int a, b, c; cin >> a >> b >> c;
        cout << c << '\n' << c << '\n';
        return 0;
    }

    for (int i = 1; i < n; i++) {
        int a, b, c; cin >> a >> b >> c;
        adj[a].emplace_back(b, c);
        adj[b].emplace_back(a, c);
    }

    int root = -1;

    for (int i = 0; i < n; i++) {
        if (sz(adj[i]) != 1) {
            root = i;
            break;
        }
    }

    assert(root != -1);
    debug(root);

    dfs(root);


    cout << mx << '\n' << mn << '\n';






















    return 0;
}