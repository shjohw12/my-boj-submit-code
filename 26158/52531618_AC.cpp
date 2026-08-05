#include<bits/stdc++.h>
// #define int ll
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









    int n, k; cin >> n >> k;

    vector<int> arr(n);
    vector<int> tree(2 * n);

    for (int i = 0; i < n; i++) {
        cin >> arr[i];
        tree[n + i] = arr[i];
    }

    for (int i = n - 1; i > 0; i--) {
        tree[i] = max(tree[i << 1], tree[i << 1 | 1]);
    }

    auto solve = [&](int le, int ri)->int {
        int ret = minf;

        le += n, ri += n;

        while (le <= ri) {
            if (le & 1) {
                ret = max(ret, tree[le]);
                ++le;
            }

            if (~ri & 1) {
                ret = max(ret, tree[ri]);
                --ri;
            }

            le >>= 1, ri >>= 1;
        }

        return ret;
    };

    auto update = [&](int x, int v)->void {
        x += n;
        tree[x] = v;
        x >>= 1;
        while (x > 0) {
            tree[x] = max(tree[x << 1], tree[x << 1 | 1]);
            x >>= 1;
        }
    };

    int lst = minf;
    int res = 0;

    int left = 0;

    int R = -1;


    while (left > 0 || R < n - 1) {
        ++res;

        while (left > 0 || R < n - 1) {
            while (R < n - 1 && left < k) {
                ++left;
                ++R;
            }

            int here = -1;

            for (int le = 0, ri = R; le <= ri;) {
                int mid = (le + ri) / 2;

                int r = solve(0, mid);
                if (r > lst) {
                    ri = mid - 1;
                    here = mid;
                }
                else {
                    le = mid + 1;
                }
            }

            if (here == -1) {
                lst = minf;
                break;
            }
            else {
                --left;
                lst = arr[here];
                update(here, minf);
            }


        }





    }






    cout << res << '\n';














    return 0;
}
