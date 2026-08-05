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















vector<int> adj[100100];

int lv[100100];
int h[100100];

int in[100100];
int out[100100];
int inv[200200];

int par[100100];

int num = 0;


void dfs(int cur, int p = -1) {
    h[cur] = 1;

    ++num;
    in[cur] = num;
    inv[num] = cur;


    for (auto nxt : adj[cur]) {
        if (nxt != p) {
            lv[nxt] = lv[cur] + 1;
            par[nxt] = cur;
            dfs(nxt, cur);
            h[cur] = max(h[cur], h[nxt] + 1);
        }
    }


    ++num;
    out[cur] = num;
    inv[num] = cur;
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


    bool ok = false;

    for (int i = 1; i <= n; i++) {
        if (sz(adj[i]) >= 3) {
            ok = true;
            break;
        }
    }



    debug(ok);

    if (ok == false) {
        cout << 0 << '\n';
        return 0;
    }



    int res = 0;


    pi rootmx = pi(-1, -1);
    pi rootmx2 = pi(-1, -1);

    dfs(1);





    for (int i = 1; i <= n; i++) {
        debug(in[i], out[i], par[i]);
        debug(h[i]);

        if (i == 1) {

            vector<pi> v;

            for (auto nxt : adj[i]) {
                v.emplace_back(h[nxt], nxt);
            }

            sort(all(v), greater<pi>());

            if (sz(adj[i]) >= 3) {
                res = max(res, v[0].first + v[1].first + v[2].first + 1);
            }

            rootmx = v[0];
            debug(sz(adj[i]));
            if (sz(adj[i]) >= 2) {
                rootmx2 = v[1];
            }

            debug(rootmx);
            debug(rootmx2);

        }
        else if (sz(adj[i]) >= 3) {
            vector<int> v;

            auto [x, y] = rootmx;

            if (!(in[y] <= in[i] && in[i] <= out[y])) {
                v.push_back(x + lv[i]);
            }

            tie(x, y) = rootmx2;

            if (sz(v) == 0 && x != -1) {
                v.push_back(x + lv[i]);
            }

            if (sz(v) == 0) {
                assert(sz(adj[1]) == 1);
                v.push_back(lv[i]);
            }

            for (auto nxt : adj[i]) {
                if (nxt != par[i]) {
                    v.push_back(h[nxt]);
                }
            }

            sort(all(v), greater<int>());

            assert(sz(v) >= 3);

            res = max(res, v[0] + v[1] + v[2] + 1);
        }







    }



    assert(res != 0);





    cout << res << '\n';







    return 0;
}