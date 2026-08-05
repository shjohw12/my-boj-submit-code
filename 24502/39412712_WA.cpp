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















int A[1001001];
int pfA[1001001];
int iA[1001001];
int pfiA[1001001];



int getsum(int *sum, int l, int r) {
    return sum[r] - sum[l - 1];
}



signed main() {
#ifdef LOCAL
    freopen("debug.txt", "w", stderr);
    freopen("output.txt", "w", stdout);
#endif
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout << fixed << setprecision(20);






    int n, k; cin >> n >> k;
    for (int i = 1; i <= n; i++) {
        cin >> A[i];
        iA[i] = A[i] * i;

        pfA[i] = pfA[i - 1] + A[i];
        pfiA[i] = pfiA[i - 1] + iA[i];
    }

    int sum = A[1];

    bool ok = true;

    int res = 0;

    for (int l = 1, r = 1;;) {
        while (sum % k != 0 && r < n) {
            ++r;
            sum += A[r];
        }

        if (r == n) {
            if (sum % k != 0) {
                ok = false;
                break;
            }
        }

        debug(l, r);

        int mn = inf;

        for (int i = l; i <= r; i++) {
            // l ~ i-1
            // i+1 ~ r
            int cur = 0;
            cur -= getsum(pfiA, l, i - 1);
            cur += getsum(pfiA, i + 1, r);
            cur += i * getsum(pfA, l, i - 1);
            cur -= i * getsum(pfA, i + 1, r);
            mn = min(mn, cur);
            // mn = min(res, cur);
            // debug(cur);
        }

        res += mn;


        if (r == n) {
            break;
        }

        l = r + 1;
        ++r;
        sum = A[r];
    }

    if (ok == false) {
        cout << "blobsad" << '\n';
    }
    else {
        cout << res << '\n';

    }




















    return 0;
}