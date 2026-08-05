#include <bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(), (x).end()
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

    vector<int> arr(n);
    for (auto &x : arr) {
        cin >> x;
    }

    auto pfsum = arr;
    for (int i = 1; i < n; i++) {
        pfsum[i] += pfsum[i - 1];
    }

    auto getsum = [&pfsum](int l, int r) -> int {
        int ret = pfsum[r];
        if (l > 0) {
            ret -= pfsum[l - 1];
        }

        return ret;
    };

    int res = 0;

    for (int i = 0, leftsum = 0; i < n - 2; i++) {
        leftsum += arr[i];

        int L = n;

        for (int le = i + 1, ri = n - 1; le <= ri;) {
            int mid = (le + ri) / 2;

            if (getsum(mid + 1, n - 1) < getsum(i + 1, mid)) {
                L = mid;
                ri = mid - 1;
            } else {
                le = mid + 1;
            }
        }

        int R = i;

        for (int le = i + 1, ri = n - 1; le <= ri;) {
            int mid = (le + ri) / 2;

            if (leftsum < getsum(mid + 1, n - 1)) {
                R = mid;
                le = mid + 1;
            } else {
                ri = mid - 1;
            }
        }

        res += max(0LL, R - L + 1);
    }

    cout << res << '\n';
}

signed main() {
#ifdef LOCAL
    freopen("input.txt", "r", stdin);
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