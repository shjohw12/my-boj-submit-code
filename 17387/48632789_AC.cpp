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


bool intersect(point p, point q, point r, point s) {
    int c1 = ccw(p, q, r);
    int c2 = ccw(p, q, s);
    int c3 = ccw(r, s, p);
    int c4 = ccw(r, s, q);

    if (c1 == 0 && c2 == 0) {
        if (p > q) {
            swap(p, q);
        }
        if (r > s) {
            swap(r, s);
        }

        // P R Q S
        // R P S Q

        if (p < r) {
            return r <= q;
        }
        else if (r < p) {
            return p <= s;
        }
        else {
            return true;
        }


    }
    return c1 != c2 && c3 != c4;
}









signed main() {
#ifdef LOCAL
    freopen("debug.txt", "w", stderr);
    freopen("output.txt", "w", stdout);
#endif
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout << fixed << setprecision(20);




    array<point, 4> points;
    for (auto& x : points) {
        cin >> x.first >> x.second;
    }


    cout << intersect(points[0], points[1], points[2], points[3]) << '\n';






















    return 0;
}