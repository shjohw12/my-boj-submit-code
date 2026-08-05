// #pragma GCC optimize("Ofast")
// #pragma GCC target("sse,sse2,sse3,ssse3,sse4,avx,avx2")
#include<bits/stdc++.h>
// #include<ext/pb_ds/assoc_container.hpp>
// #include<ext/pb_ds/tree_policy.hpp>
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
ostream &operator<<(ostream &os, tuple<auto, auto, auto> t) {
    return os << '(' << get<0>(t) << ' ' << get<1>(t) << ' ' << get<2>(t) << ')';
}
ostream &operator<<(ostream &os, tuple<auto, auto, auto, auto> t) {
    return os << '(' << get<0>(t) << ' ' << get<1>(t) << ' ' << get<2>(t) << ' ' << get<3>(t) << ')';
}
ostream &operator<<(ostream &os, tuple<auto, auto, auto, auto, auto> t) {
    return os << '(' << get<0>(t) << ' ' << get<1>(t) << ' ' << get<2>(t) << ' ' << get<3>(t) << ' ' << get<4>(t) << ')';
}
template<typename C, typename T = typename enable_if<!is_same<C, string>::value, typename C::value_type>::type>
ostream &operator<<(ostream &os, C container) {
    os << '[';
    bool flag = false;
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














inline bool yes(int x, int a, int b, int c, int d) {
    int q = min(x / 25, d);
    x -= q * 25;

    q = min(x / 10, c);
    x -= q * 10;

    q = min(x / 5, b);
    x -= q * 5;

    q = min(x, a);

    x -= q;

    return x == 0;
}





signed main() {
#ifdef LOCAL
    freopen("debug.txt", "w", stderr);
    freopen("output.txt", "w", stdout);
#endif
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout << fixed << setprecision(20);







    int x, a, b, c, d; cin >> x >> a >> b >> c >> d;



    if (yes(x, a, b, c, d) == false) {
        cout << "0 0 0 0\n";
        return 0;
    }

    int xx = x;


    for (int D = 0; D <= d; D++) {
        if (yes(x, a, b, c, D) == false) {
            continue;
        }

        x -= 25 * D;

        for (int C = 0; C <= c; C++) {
            if (yes(x, a, b, C, 0) == false) {
                continue;
            }

            x -= 10 * C;

            for (int B = 0; B <= b; B++) {
                if (yes(x, a, B, 0, 0) == false) {
                    continue;
                }

                x -= 5 * B;

                assert(0 <= x && x <= a);

                int cnt = x + B + C + D;
                auto res = tuple(x, B, C, D);

                // cout << x << ' ' << B << ' ' << C << ' ' << D << '\n';
                // return 0;

                x = xx;

                if (D != d && x >= (D + 1) * 25 && yes(x - 25 * (D + 1), a, b, c, 0)) {
                    // D+1개 사용하기

                    x -= 25 * (D + 1);

                    for (int CC = 0; CC <= c; CC++) {
                        if (yes(x, a, b, CC, 0) == false) {
                            continue;
                        }

                        x -= 10 * CC;

                        for (int BB = 0; BB <= b; BB++) {
                            if (yes(x, a, BB, 0, 0) == false) {
                                continue;
                            }

                            x -= 5 * BB;

                            assert(0 <= x && x <= a);

                            int ccnt = x + BB + CC + D + 1;

                            if (ccnt < cnt) {
                                cout << x << ' ' << BB << ' ' << CC << ' ' << D + 1 << '\n';
                            }
                            else {
                                auto [q, w, e, r] = res;
                                cout << q << ' ' << w << ' ' << e << ' ' << r << '\n';
                            }


                            return 0;

                        }
                    }


                }

                auto [q, w, e, r] = res;
                cout << q << ' ' << w << ' ' << e << ' ' << r << '\n';

                return 0;




            }
        }
    }



















    return 0;
}