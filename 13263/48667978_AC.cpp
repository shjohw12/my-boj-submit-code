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








struct Line {
    int a, b;
    Line(int a, int b) :a(a), b(b) {}
    int get(int x) {
        return a * x + b;
    }
    double cross(Line O) {
        return (b - O.b) / double(O.a - a);
    }
};














signed main() {
#ifdef LOCAL
    freopen("debug.txt", "w", stderr);
    freopen("output.txt", "w", stdout);
#endif
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout << fixed << setprecision(20);



    int n; cin >> n;
    vector<int> a(n), b(n);
    for (auto &x : a) {
        cin >> x;
    }
    for (auto &x : b) {
        cin >> x;
    }

    vector<Line> hull(1, Line(b[0], 0));

    for (int i = 1; i < n; i++) {
        int here = 0;

        int x = a[i];

        for (int le = 0, ri = sz(hull) - 1; le <= ri;) {
            if (le == ri) {
                if (hull[le].get(x) < hull[here].get(x)) {
                    here = le;
                }
                break;
            }

            int mid = (le + ri) >> 1;

            if (hull[mid].get(x) < hull[mid + 1].get(x)) {
                here = mid;
                ri = mid - 1;
            }
            else {
                le = mid + 1;
            }
        }

        int dp = hull[here].get(x);

        if (i == n - 1) {
            cout << dp << '\n';
        }
        else {
            hull.emplace_back(b[i], dp);

            while (sz(hull) >= 3) {
                auto &p = hull[sz(hull) - 3], &q = hull[sz(hull) - 2], &r = hull[sz(hull) - 1];
                if (p.cross(q) > q.cross(r)) {
                    swap(hull[sz(hull) - 2], hull.back());
                    hull.pop_back();
                }
                else {
                    break;
                }
            }
        }
    }


    if (n == 1) {
        cout << 0 << "\n";
    }











































    return 0;
}