#include <bits/stdc++.h>
#define int ll
using namespace std;
using ll = long long;
constexpr int INF = 0x3f3f3f3f3f3f3f3f;
constexpr int MINF = 0xc0c0c0c0c0c0c0c0;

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

void Main(int testCase) {
    //
    int n;
    cin >> n;

    vector<int> arr1(n);
    vector<int> arr2(n);

    for (auto &x : arr1) {
        cin >> x;
    }
    for (auto &x : arr2) {
        cin >> x;
    }

    vector<int> inv(n);

    for (int i = 0; i < n; i++) {
        inv[arr2[i]] = i;
    }

    vector<int> pretree(2 * n, 0);
    vector<int> suftree(2 * n, 1);

    auto sum = [&](int l, int r, vector<int> &tree) -> int {
        l += n;
        r += n;
        int ret = 0;
        while (l <= r) {
            if (l & 1) {
                ret += tree[l];
                ++l;
            }
            if (~r & 1) {
                ret += tree[r];
                --r;
            }
            l >>= 1;
            r >>= 1;
        }
        return ret;
    };

    auto update = [&](int x, int v, vector<int> &tree) -> void {
        x += n;
        tree[x] += v;
        x >>= 1;
        while (x > 0) {
            tree[x] = tree[2 * x] + tree[2 * x + 1];
            x >>= 1;
        }
    };

    for (int i = n - 1; i > 0; i--) {
        suftree[i] = suftree[2 * i] + suftree[2 * i + 1];
    }

    int res = 0;

    for (auto x : arr1) {
        int where = inv[x];
        update(where, -1, suftree);

        res += sum(0, where - 1, pretree) * sum(where + 1, n - 1, suftree);

        update(where, 1, pretree);
    }

    if (res == 0) {
        cout << "Attention is what I want" << '\n';
    } else {
        cout << "My heart has gone to paradise" << '\n' << res << '\n';
    }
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