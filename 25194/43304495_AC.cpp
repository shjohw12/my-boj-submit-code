#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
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
template<typename... args> ostream &print_tuple(ostream &os, tuple<args...> t) {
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





















signed main() {
#ifdef LOCAL
    freopen("debug.txt", "w", stderr);
    freopen("output.txt", "w", stdout);
#endif
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout << fixed << setprecision(20);




    int n; cin >> n;
    vector<int> cnt(7);
    for (int i = 0; i < n; i++) {
        int a; cin >> a;
        cnt[a % 7]++;
    }

    for (int i = 0; i < 7; i++) {
        cnt[i] %= 7;
    }


    vector<int> dp(7);

    for (int i0 = 0; i0 <= cnt[0]; i0++) {

        for (int i1 = 0; i1 <= cnt[1]; i1++) {


            for (int i2 = 0; i2 <= cnt[2]; i2++) {

                for (int i3 = 0; i3 <= cnt[3]; i3++) {


                    for (int i4 = 0; i4 <= cnt[4]; i4++) {



                        for (int i5 = 0; i5 <= cnt[5]; i5++) {



                            for (int i6 = 0; i6 <= cnt[6]; i6++) {

                                int a = i0 * 0 + i1 * 1 + i2 * 2 + i3 * 3 + i4 * 4 + i5 * 5 + i6 * 6;
                                a %= 7;
                                dp[a] = 1;


                            }

                        }

                    }

                }


            }

        }


    }







    cout << (dp[4] == 1 ? "YES" : "NO") << '\n';
















    return 0;
}