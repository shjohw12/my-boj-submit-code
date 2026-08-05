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
















bool can(int x, int a, int b, int c, int d) {
    int q = min(x / 25, d);

    x -= 25 * q;

    q = min(x / 10, c);

    x -= 10 * q;

    q = min(x / 5, b);

    x -= 5 * q;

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





    int X, A, B, C, D; cin >> X >> A >> B >> C >> D;

    int cnt = minf;
    auto res = tuple(-1, -1, -1, -1);

    int XX = X;


    for (int d = 0; d <= D; d += 2) {

        if (d * 25 > X) {
            break;
        }

        // d개 사용했을 때 가능?

        if (can(X - 25 * d, A, B, C, 0) == false) {
            continue;
        }

        X -= 25 * d;


        for (int c = 0; c <= C; c++) {
            if (can(X - 10 * c, A, B, 0, 0) == false) {
                continue;
            }

            X -= 10 * c;

            for (int b = 0; b <= B; b++) {
                if (can(X - 5 * b, A, 0, 0, 0) == false) {
                    continue;
                }

                X -= 5 * b;

                assert(0 <= X && X <= A);

                cnt = X + b + c + d;

                res = tuple(X, b, c, d);

                break;
            }

            break;
        }

        break;
    }


    X = XX;

    for (int d = 1; d <= D; d += 2) {
        if (d * 25 > X) {
            break;
        }

        debug(d);

        // d개 사용했을 때 가능?

        if (can(X - 25 * d, A, B, C, 0) == false) {
            continue;
        }

        X -= 25 * d;


        for (int c = 0; c <= C; c++) {
            if (can(X - 10 * c, A, B, 0, 0) == false) {
                continue;
            }

            X -= 10 * c;

            for (int b = 0; b <= B; b++) {
                if (can(X - 5 * b, A, 0, 0, 0) == false) {
                    continue;
                }

                X -= 5 * b;

                debug(X, b, c, d);

                assert(0 <= X && X <= A);

                if (X + b + c + d > cnt) {
                    cnt = X + b + c + d;
                    res = tuple(X, b, c, d);
                }



                break;
            }

            break;
        }

        break;
    }



    if (cnt == minf) {
        cout << "0 0 0 0" << '\n';
    }
    else {
        auto [p, q, r, s] = res;

        cout << p << ' ' << q << ' ' << r << ' ' << s << '\n';
    }



















    return 0;
}