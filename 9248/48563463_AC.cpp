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




    string s; cin >> s;
    int n = sz(s);

    vector<int> sa(n), ord(2 * n, minf), ord_nxt(2 * n, minf);

    iota(all(sa), 0);

    for (int i = 0; i < n; i++) {
        ord[i] = s[i];
    }


    for (int d = 1; ord[sa[n - 1]] != n - 1; d <<= 1) {
        debug(ord);

        sort(all(sa), [&](int i, int j) {
            return ord[i] != ord[j] ? ord[i] < ord[j] : ord[i + d] < ord[j + d];
            });

        ord_nxt[sa[0]] = 0;

        for (int i = 0; i < n - 1; i++) {
            // debug(ord[sa[i]], ord[sa[i + 1]], ord[sa[i] + d], ord[sa[i + 1] + d]);

            if (ord[sa[i]] == ord[sa[i + 1]] && ord[sa[i] + d] == ord[sa[i + 1] + d]) {
                ord_nxt[sa[i + 1]] = ord_nxt[sa[i]];
            }
            else {
                ord_nxt[sa[i + 1]] = ord_nxt[sa[i]] + 1;
            }
        }

        swap(ord, ord_nxt);
    }

    vector<int> lcp(n);

    for (int i = 0, k = 0; i < n; i++) {
        if (ord[i] != n - 1) {
            int j = sa[ord[i] + 1];
            while (i + k < n && j + k < n && s[i + k] == s[j + k]) {
                ++k;
            }
        }
        lcp[ord[i]] = k;
        if (k) {
            --k;
        }
    }


    for (int i = 0; i < n; i++) {
        cout << sa[i] + 1 << ' ';
    }
    cout << "\nx ";
    for (int i = 0; i < n - 1; i++) {
        cout << lcp[i] << ' ';
    }
    cout << '\n';



















    return 0;
}