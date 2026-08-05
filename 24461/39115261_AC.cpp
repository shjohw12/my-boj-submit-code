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





















signed main() {
#ifdef LOCAL
    freopen("debug.txt", "w", stderr);
    freopen("output.txt", "w", stdout);
#endif
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout << fixed << setprecision(20);







    int n; cin >> n;
    vector<vector<int>> adj(n);

    for (int i = 1; i < n; i++) {
        int a, b; cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    vector<pi> leafs;
    vector<int> ddeg(n);

    for (int i = 0; i < n; i++) {
        ddeg[i] = sz(adj[i]);
        if (ddeg[i] == 1) {
            leafs.emplace_back(i, 0);
        }
    }



    vector<int> res;

    for (int le = 0, ri = n; le <= ri;) {
        int mid = (le + ri) / 2;

        vector<int> vis(n);

        auto que = leafs;

        for (auto [x, _] : que) {
            vis[x] = 1;
        }

        vector<int> died;

        auto deg = ddeg;

        for (int top = 0; top < sz(que); top++) {
            auto [cur, lv] = que[top];

            if (lv == mid) {
                break;
            }
            died.push_back(cur);

            for (auto nxt : adj[cur]) {
                if (vis[nxt] == 0) {
                    --deg[nxt];
                    if (deg[nxt] == 1) {
                        vis[nxt] = 1;
                        que.emplace_back(nxt, lv + 1);
                    }
                }
            }
        }

        vector<int> live(n, 1);

        for (auto x : died) {
            live[x] = 0;
        }

        vector<int> curres;

        for (int i = 0; i < n; i++) {
            if (live[i]) {
                curres.push_back(i);
            }
        }

        // live 정점들이 일직선인가??

        bool ok = true;

        function<void(int, bool)> dfs = [&](int cur, bool root) {
            live[cur] = 0;
            int cnt = 0;
            for (auto nxt : adj[cur]) {
                if (live[nxt]) {
                    ++cnt;
                    dfs(nxt, false);
                }
            }
            if (root == false && cnt >= 2) {
                ok = false;
            }
            else if (root && cnt >= 3) {
                ok = false;
            }
        };




        for (int i = 0; i < n; i++) {
            if (live[i]) {
                dfs(i, true);
                break;
            }
        }


        if (ok) {
            swap(res, curres);
            ri = mid - 1;
        }
        else {
            le = mid + 1;
        }




    }



    sort(all(res));

    for (auto x : res) {
        cout << x << ' ';
    }

    cout << '\n';

















    return 0;
}