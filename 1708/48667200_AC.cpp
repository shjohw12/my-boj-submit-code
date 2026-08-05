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







using point = pair<int, int>;



point operator-(point p, point q) {
    p.first -= q.first;
    p.second -= q.second;
    return p;
}

int operator*(point p, point q) {
    return p.first * q.second - p.second * q.first;
}

int ccw(point p, point q, point r) {
    int d = (q - p) * (r - q);
    return d < 0 ? -1 : (d > 0);
}




int lstccw(vector<point> &v) {
    return ccw(v[sz(v) - 3], v[sz(v) - 2], v[sz(v) - 1]);
}





signed main() {
#ifdef LOCAL
    freopen("debug.txt", "w", stderr);
    freopen("output.txt", "w", stdout);
#endif
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout << fixed << setprecision(20);






    int n; cin >> n;

    vector<point> arr(n);
    for (auto &x : arr) {
        cin >> x.first >> x.second;
    }

    sort(all(arr));

    vector<point> uhull, dhull;

    for (auto x : arr) {
        uhull.push_back(x);
        dhull.push_back(x);

        while (sz(uhull) >= 3) {
            if (lstccw(uhull) != -1) {
                swap(uhull[sz(uhull) - 2], uhull.back());
                uhull.pop_back();
            }
            else {
                break;
            }
        }

        while (sz(dhull) >= 3) {
            if (lstccw(dhull) != 1) {
                swap(dhull[sz(dhull) - 2], dhull.back());
                dhull.pop_back();
            }
            else {
                break;
            }
        }

    }



    cout << sz(uhull) + sz(dhull) - 2 << '\n';





































    return 0;
}