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













using point = pair<int, int>;

point operator-(point i, point j) {
    i.first -= j.first;
    i.second -= j.second;
    return i;
}

int operator*(point i, point j) {
    return i.first * j.second - i.second * j.first;
}

int ccw(point p, point q, point r) {
    int d = (q - p) * (r - q);
    return d < 0 ? -1 : (d > 0);
}





signed main() {
#ifdef LOCAL
    freopen("debug.txt", "w", stderr);
    freopen("output.txt", "w", stdout);
#endif
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout << fixed << setprecision(20);



    // array<point, 3> points;
    // for (auto& x : points) {
        // cin >> x.first >> x.second;
    // }
// 
    // cout << ccw(points[0], points[1], points[2]) << '\n';

    int n; cin >> n;
    vector<point> points(n);
    for (auto& x : points) {
        cin >> x.first >> x.second;
    }

    swap(points[0], *min_element(all(points)));

    sort(points.begin() + 1, points.end(), [&](point i, point j) {
        int d = ccw(points[0], i, j);
        return d ? d == 1 : i < j;
        });

    vector<point> stk(1, points[0]);

    stk.reserve(n);

    for (int i = 1; i < n; i++) {
        stk.push_back(points[i]);

        while (sz(stk) >= 3) {
            if (ccw(stk[sz(stk) - 3], stk[sz(stk) - 2], stk[sz(stk) - 1]) != 1) {
                swap(stk[sz(stk) - 2], stk[sz(stk) - 1]);
                stk.pop_back();
            }
            else {
                break;
            }
        }
    }

    cout << sz(stk) << '\n';


























    return 0;
}