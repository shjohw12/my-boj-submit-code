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















const int dx[] = { -1,0,1,0 };
const int dy[] = { 0,-1,0,1 };


inline int xy2idx(int x, int y) {
    x += 1e6, y += 1e6;

    return x * 1e7 + y;
}

int sf[1010];

signed main() {
#ifdef LOCAL
    freopen("debug.txt", "w", stderr);
    freopen("output.txt", "w", stdout);
#endif
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout << fixed << setprecision(20);






    int n, k; cin >> n >> k;

    vector<pair<int, int>> arr(n);
    for (auto& x : arr) {
        char ch; cin >> ch;
        if (ch == 'E') {
            x.first = 3;
        }
        else if (ch == 'W') {
            x.first = 1;
        }
        else if (ch == 'S') {
            x.first = 2;
        }
        else {
            x.first = 0;
        }
        cin >> x.second;
    }


    unordered_map<int, vector<int>> mp;

    int x = 0, y = 0;
    int t = 0;

    for (int i = 0; i < n; i++) {
        auto [d, L] = arr[i];
        for (int j = 0; j < L; j++) {
            ++t;
            x += dx[d], y += dy[d];
            debug(x, y);
            mp[xy2idx(x, y)].push_back(t);
        }
    }


    vector<vector<int>> v;
    v.reserve(sz(mp));

    for (auto [_, vv] : mp) {
        v.push_back(vv);
    }


    int res = -1;

    for (int le = 1, ri = int(1e6) + 5; le <= ri;) {
        int mid = (le + ri) / 2;

        int vvv = 0;

        for (auto vv : v) {
            int tt = vv[0];
            for (int i = 1; i < sz(vv); i++) {
                if (vv[i] - tt >= mid) {
                    ++vvv;
                    tt = vv[i];
                }
            }
        }
        

        if (vvv >= k) {
            res = mid;
            le = mid + 1;
        }
        else {
            ri = mid - 1;
        }

    }







    cout << res << '\n';


















    return 0;
}