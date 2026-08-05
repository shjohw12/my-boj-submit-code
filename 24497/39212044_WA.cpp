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
















int par[500500];
int A[500500];
int X[500500];
int Y[500500];




int Find(int x) {
    if (par[x] == -1) {
        return x;
    }

    int p = par[x];

    int ret = Find(p);

    Y[x] += (X[x] == 1 ? -1 : 1) * Y[p];
    X[x] ^= X[p];

    return par[x] = ret;
}


void Union(int i, int j, int k) {
    int f = Find(i), g = Find(j);

    if (f == g) {
        if (X[i] == X[j]) {
            k -= Y[i] + Y[j];

            if (X[i] == 1) {
                k = -k;
            }

            assert(k % 2 == 0);
            k /= 2;

            A[f] = k;
        }
    }
    else {
        if (A[g] != inf) {
            par[g] = f;
            Y[g] = (-Y[i] - Y[j] + k) * (X[j] == 1 ? -1 : 1);
            X[g] = X[i] ^ X[j] ^ 1;
        }
        else {
            par[f] = g;
            Y[f] = (-Y[i] - Y[j] + k) * (X[i] == 1 ? -1 : 1);
            X[f] = X[i] ^ X[j] ^ 1;
        }
    }
}




signed main() {
#ifdef LOCAL
    freopen("debug.txt", "w", stderr);
    freopen("output.txt", "w", stdout);
#endif
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout << fixed << setprecision(20);






    int n, m; cin >> n >> m;

    memset(par, -1, sizeof(par));
    memset(A, 0x3f, sizeof(A));


    while (m--) {
        int a, b, c; cin >> a >> b >> c;
        Union(a, b, c);
    }

    bool err = false;

    for (int i = 1; i <= n; i++) {
        int f = Find(i);
        if (A[f] == inf) {
            err = true;
        }
    }


    if (err) {
        cout << "ERROR" << '\n';
    }
    else {
        for (int i = 1; i <= n; i++) {
            int f = Find(i);
            cout << (X[i] == 1 ? -1 : 1) * A[f] + Y[i] << ' ';
        }
        cout << '\n';
    }




















    return 0;
}