#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

#ifdef LOCAL
ostream &operator<<(ostream &os, pair<auto, auto> p) {
    return os << '(' << p.first << ' ' << p.second << ')';
}
template<typename T, size_t N> struct tuplePrinter {
    static ostream &print(ostream &os, T t) { return tuplePrinter<T, N - 1>::print(os, t) << ' ' << get<N - 1>(t); }
};
template<typename T> struct tuplePrinter<T, 1> {
    static ostream &print(ostream &os, T t) { return os << get<0>(t); }
};
template<typename ...args> ostream &print_tuple(ostream &os, tuple<args...> t) {
    return tuplePrinter<decltype(t), sizeof...(args)>::print(os << '(', t) << ')';
}
template<typename ...args> ostream &operator<<(ostream &os, const tuple<args...> t) {
    return print_tuple(os, t);
}
ostream &operator<<(ostream &os, priority_queue<auto, auto, auto> v) {
    bool flag = false;
    os << '[';
    while (sz(v)) {
        if (flag) {
            os << ' ';
        }
        flag = true;
        os << v.top();
        v.pop();
    }
    os << ']';
    return os;
}
template<typename C, typename T = typename enable_if<!is_same<C, string>::value, typename C::value_type>::type>
ostream &operator<<(ostream &os, C container) {
    bool flag = false;
    os << '[';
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
    vector<double> P(n);


    double res = 0;

    for (int i = 0; i < n; i++) {
        cin >> P[i];
        res += P[i];
    }

    vector<vector<int>> adj(n);

    for (int i = 1; i < n; i++) {
        int a, b; cin >> a >> b;
        --a, --b;
        adj[a].push_back(b);
        adj[b].push_back(a);
        res += (1 - P[a]) * P[b] + (1 - P[b]) * P[a];
    }


    cout << res << '\n';

    queue<int> que;
    que.push(0);


    vector<int> par(n, -1);


    int num = 0;


    vector<int> mat(n);
    vector<int> inv(n);

    while (sz(que)) {
        int cur = que.front(); que.pop();
        mat[cur] = num;
        inv[num] = cur;
        ++num;

        for (int i = 0; i < sz(adj[cur]); i++) {
            if (adj[cur][i] == par[cur]) {
                swap(adj[cur][i], adj[cur].back());
                break;
            }
        }

        for (auto nxt : adj[cur]) {
            if (par[cur] != nxt) {
                par[nxt] = cur;
                que.push(nxt);
            }
        }
    }

    // debug(par);
    // debug(mat, inv);

    vector<double> seg(2 * n);

    for (int i = n, j = 0; i < 2 * n; i++, j++) {
        seg[i] = P[inv[j]];
    }
    for (int i = n - 1; i >= 1; i--) {
        seg[i] = seg[2 * i] + seg[2 * i + 1];
    }


    auto solve = [&](int le, int ri) -> double {
        le += sz(seg) / 2, ri += sz(seg) / 2;

        double ret = 0;

        while (le <= ri) {
            if (le & 1) {
                ret += seg[le];
                ++le;
            }

            if (~ri & 1) {
                ret += seg[ri];
                --ri;
            }


            le /= 2, ri /= 2;
        }

        return ret;
    };

    auto update = [&](int idx, double val) {

        idx += sz(seg) / 2;
        seg[idx] = val;

        idx /= 2;

        while (idx > 0) {
            seg[idx] = seg[idx * 2] + seg[idx * 2 + 1];
            idx /= 2;
        }
    };




    int Q; cin >> Q;

    while (Q--) {
        int a; double b; cin >> a >> b;
        --a;

        // debug(a);

        res += b - P[a];
        res += (b - P[a]) * (sz(adj[a]));

        if (a == 0) {
            res += -2 * (b - P[a]) * (solve(1, sz(adj[0])));
        }
        else {
            if (sz(adj[a]) != 1) {
                int fchd = adj[a][0];
                res += -2 * (b - P[a]) * (solve(mat[fchd], mat[fchd] + sz(adj[a]) - 2));
            }

            res += -2 * (b - P[a]) * P[par[a]];
        }


        update(mat[a], b);

        P[a] = b;


        cout << res << '\n';


    }











































    return 0;
}