#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
#ifdef LOCAL
template<typename T1, typename T2>
ostream& operator<<(ostream& os, pair<T1, T2> p) {
    return os << '(' << p.first << ' ' << p.second << ')';
}
template<typename T, size_t N> struct tuplePrinter {
    static ostream& print(ostream& os, T t) { return tuplePrinter<T, N - 1>::print(os, t) << ' ' << get<N - 1>(t); }
};
template<typename T> struct tuplePrinter<T, 1> {
    static ostream& print(ostream& os, T t) { return os << get<0>(t); }
};
template<typename ...args> ostream& print_tuple(ostream& os, tuple<args...> t) {
    return tuplePrinter<decltype(t), sizeof...(args)>::print(os << '(', t) << ')';
}
template<typename ...args> ostream& operator<<(ostream& os, const tuple<args...> t) {
    return print_tuple(os, t);
}
template<typename T1, typename T2, typename T3>
ostream& operator<<(ostream& os, priority_queue<T1, T2, T3> v) {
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
ostream& operator<<(ostream& os, C container) {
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
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;





















signed main() {
#ifdef LOCAL
    freopen("debug.txt", "w", stderr);
    freopen("output.txt", "w", stdout);
#endif
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout << fixed << setprecision(20);





    int n; cin >> n;
    vector<int> p(n + 1);
    for (int i = 1; i <= n; i++) {
        cin >> p[i];
    }
    for (int i = 1; i <= n; i++) {
        p[i] += p[i - 1];
    }

    vector<vector<int>> tree(2 * n);

    for (int i = n, j = 1; i < 2 * n; i++, j++) {
        tree[i].push_back(p[j]);
    }
    for (int i = n - 1; i > 0; i--) {
        tree[i].resize(sz(tree[2 * i]) + sz(tree[2 * i + 1]));
        merge(all(tree[2 * i]), all(tree[2 * i + 1]), tree[i].begin());
    }

    debug(tree);

    auto solve = [&](int l, int r, int x)->int {
        l += n - 1, r += n - 1;

        int ret = inf;

        while (l <= r) {
            if (l & 1) {
                auto it = lower_bound(all(tree[l]), x);
                if (it != tree[l].end()) {
                    ret = min(ret, *it);
                }
                ++l;
            }
            if (~r & 1) {
                auto it = lower_bound(all(tree[r]), x);
                if (it != tree[r].end()) {
                    ret = min(ret, *it);
                }
                --r;
            }
            l >>= 1, r >>= 1;
        }

        debug(ret);

        return ret;
    };

    vector<int> zip(p.begin() + 1, p.end());
    sort(all(zip));
    zip.erase(unique(all(zip)), zip.end());

    int Q; cin >> Q;
    while (Q--) {
        int l, r; cin >> l >> r;
        int L = (r + 2 * l) / 3;
        int R = (2 * r + l - 1) / 3;
        debug(L, R);
        int x = (p[r] + p[l - 1]) / 2;
        int idx = lower_bound(all(zip), x) - zip.begin();

        int res = abs(p[r] - 2 * p[(l + r) / 2] + p[l - 1]);

        for (int i = max(0LL, idx - 2); i <= min(sz(zip) - 1, idx + 2); i++) {
            int ret = solve(L, R, zip[i]);
            debug(r);
            res = min(res, abs(p[r] - 2 * ret + p[l - 1]));
        }


        cout << res << '\n';
    }























    return 0;
}