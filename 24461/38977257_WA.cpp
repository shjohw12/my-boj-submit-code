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
    if (n == 2) {
        cout << "0 1" << '\n';
        return 0;
    }

    vector<vector<int>> adj(n);

    vector<int> ddeg(n);

    for (int i = 1; i < n; i++) {
        int a, b; cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
        ++ddeg[a], ++ddeg[b];
    }

    int root = -1;

    for (int i = 0; i < n; i++) {
        if (sz(adj[i]) != 1) {
            root = i;
            break;
        }
    }

    assert(root != -1);


    vector<int> leafs;

    vector<int> par(n, -1);
    vector<int> dep(n);

    function<void(int)> dfs = [&](int cur) {
        bool leaf = true;
        for (auto nxt : adj[cur]) {
            if (nxt != par[cur]) {
                leaf = false;
                par[nxt] = cur;
                dep[nxt] = dep[cur] + 1;
                dfs(nxt);
            }
        }

        if (leaf) {
            leafs.push_back(cur);
        }
    };

    dfs(root);

    debug(root);

    int mxdep = *max_element(all(dep));

    vector<int> res;

    for (int le = 0, ri = mxdep; le <= ri;) {
        int mid = (le + ri) / 2;
        // debug(mid);

        auto que = leafs;

        auto deg = ddeg;

        vector<int> lv(n);
        vector<int> vis(n);

        for (int top = 0; top < sz(que); top++) {
            // debug(que);
            int cur = que[top];
            debug(cur, lv[cur]);
            if (lv[cur] == mid) {
                break;
            }
            vis[cur] = 1;

            int p = par[cur];
            if (p == 0) {
                debug(cur, p);
            }
            --deg[p];
            if (deg[p] == 0) {
                if (p == 0) {
                    debug(cur, p);
                }
                lv[p] = lv[cur] + 1;
                que.push_back(p);
            }
        }

        debug(lv);

        debug(mid, vis);

        vector<int> ret;

        int curdep = -1;
        int curroot = -1;

        for (int i = 0; i < n; i++) {
            if (vis[i] == 0) {
                ret.push_back(i);
                if (dep[i] > curdep) {
                    curdep = dep[i];
                    curroot = i;
                }
            }
        }

        bool ok = true;

        function<void(int)> gogo = [&](int cur) {
            int cnt = 0;
            vis[cur] = 1;
            for (auto nxt : adj[cur]) {
                if (vis[nxt] == 0) {
                    ++cnt;
                    if (cnt == 2) {
                        ok = false;
                        return;
                    }
                    gogo(nxt);
                }
            }
        };

        gogo(curroot);


        if (ok) {
            le = mid + 1;
            swap(res, ret);
        }
        else {
            ri = mid - 1;
        }
    }



    sort(all(res));

    for (auto x : res) {
        cout << x << ' ';
    }

    cout << '\n';



















    return 0;
}