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
        tree[i].erase(unique(all(tree[i])), tree[i].end());
    }

    debug(p);

    auto solve = [&](int l, int r, int x, int pr, int pl)->int {
        l += n - 1, r += n - 1;

        int ret = inf;

        while (l <= r) {
            if (l & 1) {
                if (x == 41) {
                    debug(tree[l]);
                }

                auto it = lower_bound(all(tree[l]), x);

                auto jt = it;

                for (int t = 0; t < 5; t++) {
                    if (it == tree[l].end()) {
                        break;
                    }
                    ret = min(ret, abs(pr - 2 * (*it) + pl));
                    ++it;
                }

                it = jt;

                for (int t = 0; t < 5; t++) {
                    if (it == tree[l].begin()) {
                        break;
                    }
                    --it;
                    ret = min(ret, abs(pr - 2 * (*it) + pl));
                }

                ++l;
            }
            if (~r & 1) {
                auto it = lower_bound(all(tree[r]), x);

                auto jt = it;

                for (int t = 0; t < 5; t++) {
                    if (it == tree[r].end()) {
                        break;
                    }
                    ret = min(ret, abs(pr - 2 * (*it) + pl));
                    ++it;
                }

                it = jt;

                for (int t = 0; t < 5; t++) {
                    if (it == tree[r].begin()) {
                        break;
                    }
                    --it;
                    ret = min(ret, abs(pr - 2 * (*it) + pl));
                }

                --r;
            }
            l >>= 1, r >>= 1;
        }

        return ret;
    };

    int Q; cin >> Q;
    while (Q--) {
        int l, r; cin >> l >> r;
        int L = (r + 2 * l) / 3;
        int R = (2 * r + l - 1) / 3;
        int x = (p[r] + p[l - 1]) / 2;
        debug(x);

        int pr = p[r];
        int pl = p[l - 1];

        cout << solve(L, R, x, pr, pl) << '\n';
    }























    return 0;
}