// #pragma GCC optimize("Ofast")
// #pragma GCC target("sse,sse2,sse3,ssse3,sse4,avx,avx2")
#include<bits/stdc++.h>
// #include<ext/pb_ds/assoc_container.hpp>
// #include<ext/pb_ds/tree_policy.hpp>
// #include<ext/rope>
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















int pf[100100];
bool pfail[100100];
int sf[100100];
bool sfail[100100];
char S[100100];





signed main() {
#ifdef LOCAL
    freopen("debug.txt", "w", stderr);
    freopen("output.txt", "w", stdout);
#endif
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout << fixed << setprecision(20);




    cin >> (S + 1);

    int n = strlen(S + 1);

    for (int i = 1; i <= n; i++) {
        pf[i] = S[i] == '(' ? 1 : -1;
        pf[i] += pf[i - 1];
        if (pf[i] < 0) {
            pfail[i] = true;
        }
        pfail[i] |= pfail[i - 1];
    }

    for (int i = n; i >= 1; i--) {
        sf[i] = S[i] == ')' ? 1 : -1;
        sf[i] += sf[i + 1];
        if (sf[i] < 0) {
            sfail[i] = true;
        }
        sfail[i] |= sfail[i + 1];
    }


    int res = 0;

    for (int i = 1; i <= n; i++) {
        // debug(pfail[i - 1], sfail[i + 1]);
        // debug(pf[i], sf[i]);
        if (pfail[i - 1] || sfail[i + 1]) {
            continue;
        }
        if (S[i] == '(') {
            if (pf[i - 1] - 1 >= 0 && pf[i - 1] - 1 == sf[i + 1]) {
                ++res;
            }
        }
        else {
            if (sf[i + 1] - 1 >= 0 && pf[i - 1] == sf[i + 1] - 1) {
                ++res;
            }
        }
    }


    cout << res << '\n';

























    return 0;
}