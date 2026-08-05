#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(), (x).end()
using namespace std;
using ll = long long;
constexpr int INF = 0x3f3f3f3f3f3f3f3f;
constexpr int MINF = 0xc0c0c0c0c0c0c0c0;

using namespace __gnu_pbds;

template <typename T, typename U = less<T>>
using ordered_set =
    tree<T, null_type, U, rb_tree_tag, tree_order_statistics_node_update>;

/* order_of_key(k): The number of items in a set that are strictly smaller than
 * k */
/* find_by_order(k): It returns an iterator to the k-th(0-based) element */

#ifdef LOCAL
template <typename T, typename U>
ostream &operator<<(ostream &os, pair<T, U> p) {
    return os << '(' << p.first << ' ' << p.second << ')';
}
template <typename T, size_t N> struct tuplePrinter {
    static ostream &print(ostream &os, T t) {
        return tuplePrinter<T, N - 1>::print(os, t) << ' ' << get<N - 1>(t);
    }
};
template <typename T> struct tuplePrinter<T, 1> {
    static ostream &print(ostream &os, T t) { return os << get<0>(t); }
};
template <typename... args>
ostream &print_tuple(ostream &os, tuple<args...> t) {
    return tuplePrinter<decltype(t), sizeof...(args)>::print(os << '(', t)
           << ')';
}
template <typename... args>
ostream &operator<<(ostream &os, const tuple<args...> t) {
    return print_tuple(os, t);
}
template <typename T, typename U, typename V>
ostream &operator<<(ostream &os, priority_queue<T, U, V> v) {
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
template <typename C,
          typename T = typename enable_if<!is_same<C, string>::value,
                                          typename C::value_type>::type>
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
template <typename Head, typename... Tail> void debug_out(Head H, Tail... T) {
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

vector<int> subcnt[2];
vector<int> sub[2];
vector<int> top[2];

void getsub(int cur, int par, bool w, int all,
            vector<vector<pair<int, int>>> &adj) {

    subcnt[w][cur] = 1;

    for (auto &[nxt, weight] : adj[cur]) {
        if (nxt != par) {
            getsub(nxt, cur, w, all, adj);
            sub[w][cur] += sub[w][nxt] + weight * subcnt[w][nxt];
            subcnt[w][cur] += subcnt[w][nxt];
        }
    }
}

void gettop(int cur, int par, bool w, int all,
            vector<vector<pair<int, int>>> &adj) {
    int allsum = top[w][cur] + sub[w][cur];

    for (auto &[nxt, weight] : adj[cur]) {
        if (nxt != par) {
            top[w][nxt] = allsum - (sub[w][nxt] + weight * subcnt[w][nxt]) +
                          (weight * (all - subcnt[w][nxt]));
        }
    }

    for (auto &[nxt, weight] : adj[cur]) {
        if (nxt != par) {
            gettop(nxt, cur, w, all, adj);
        }
    }
}

void Main(int testCase) {
    //
    int n;
    cin >> n;
    subcnt[0].resize(n);
    sub[0].resize(n);
    top[0].resize(n);

    vector<vector<pair<int, int>>> adj_e(n);
    for (int i = 0; i < n - 1; i++) {
        int a, b, c;
        cin >> a >> b >> c;
        --a, --b;
        adj_e[a].emplace_back(b, c);
        adj_e[b].emplace_back(a, c);
    }

    int m;
    cin >> m;

    subcnt[1].resize(m);
    sub[1].resize(m);
    top[1].resize(m);

    vector<vector<pair<int, int>>> adj_w(m);

    for (int i = 0; i < m - 1; i++) {
        int a, b, c;
        cin >> a >> b >> c;
        --a, --b;
        adj_w[a].emplace_back(b, c);
        adj_w[b].emplace_back(a, c);
    }

    debug(adj_w[2]);

    getsub(0, -1, false, n, adj_e);
    gettop(0, -1, false, n, adj_e);

    debug("test");

    getsub(0, -1, true, m, adj_w);
    gettop(0, -1, true, m, adj_w);

    debug(sub[0]);
    debug(top[0]);

    debug(sub[1]);
    debug(top[1]);

    pair<int, int> node_e = pair<int, int>(INF, 0);

    for (int i = 0; i < n; i++) {
        node_e = min(node_e, pair<int, int>(sub[0][i] + top[0][i], i));
    }

    pair<int, int> node_w = pair<int, int>(INF, 0);

    for (int i = 0; i < m; i++) {
        node_w = min(node_w, pair<int, int>(sub[1][i] + top[1][i], i));
    }

    cout << node_e.second + 1 << ' ' << node_w.second + 1 << '\n';
    cout << (node_e.first) * m + (node_w.first) * n + n * m << '\n';
}

signed main() {
#ifdef LOCAL
    freopen("output.txt", "w", stdout);
    freopen("debug.txt", "w", stderr);
#endif
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout << fixed << setprecision(20);

    int TestCase = 1;
    // cin >> TestCase;

    for (int testCase = 0; testCase < TestCase; testCase++) {
        Main(testCase);
    }

    return 0;
}