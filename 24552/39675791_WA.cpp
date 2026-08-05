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






char S[100100];
int A[100100];
int P[100100];

struct node {
    int pf, all;
};

node tree[100100 * 4];

void init(int nidx, int st, int en) {
    if (st == en) {
        tree[nidx] = { A[st], A[st] };
        return;
    }

    int mid = (st + en) / 2;

    init(nidx << 1, st, mid);
    init(nidx << 1 | 1, mid + 1, en);

    node &ln = tree[nidx << 1], &rn = tree[nidx << 1 | 1];

    tree[nidx].pf = min(ln.pf, ln.all + rn.pf);
    tree[nidx].all = ln.all + rn.all;
}

node solve(int nidx, int st, int en, int le, int ri) {
    if (le > ri || st > ri || en < le) {
        return { 0,0 };
    }

    if (le <= st && en <= ri) {
        return tree[nidx];
    }

    node ret;

    int mid = (st + en) / 2;

    node ln = solve(nidx << 1, st, mid, le, ri), rn = solve(nidx << 1 | 1, mid + 1, en, le, ri);

    ret.pf = max(ln.pf, ln.all + rn.pf);
    ret.all = ln.all + rn.all;

    return ret;
}

void update(int nidx, int st, int en, int idx, int val) {
    if (st == en) {
        tree[nidx] = { val,val };
        return;
    }


    int mid = (st + en) / 2;

    if (idx <= mid) {
        update(nidx << 1, st, mid, idx, val);
    }
    else {
        update(nidx << 1 | 1, mid + 1, en, idx, val);
    }

    node &ln = tree[nidx << 1], &rn = tree[nidx << 1 | 1];

    tree[nidx].pf = max(ln.pf, ln.all + rn.pf);
    tree[nidx].all = ln.all + rn.all;
}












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
        A[i] = S[i] == '(' ? 1 : -1;
    }

    init(1, 1, n);

    int res = 0;


    for (int i = 1; i <= n; i++) {
        if ((A[n] == 1 && S[i] == '(') || (A[n] == -1 && S[i] == ')')) {
            node L = solve(1, 1, n, 1, i - 1);
            node R = solve(1, 1, n, i + 1, n);

            debug(i, L.pf, L.all, R.pf, R.all);

            if (L.pf >= 0 && L.all + R.pf >= 0) {
                ++res;
            }
        }



    }














    cout << res << '\n';






    return 0;
}