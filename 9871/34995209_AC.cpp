#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;


vector<int> compose(vector<int> a, vector<int> b) {
    vector<int> ret(sz(a));
    for (int i = 0; i < sz(a); i++) {
        ret[i] = a[b[i]];
    }
    return ret;
}


vector<int> solve(vector<int> a, int b) {
    if (b == 1) {
        return a;
    }

    vector<int> L = solve(a, b / 2);
    vector<int> ret = compose(L, L);
    if (b & 1) {
        ret = compose(ret, a);
    }

    return ret;
}



signed main() {
    ios::sync_with_stdio(0); cin.tie(0);


    int n, m, Q; cin >> n >> m >> Q;
    vector<int> P(n);
    for (int i = 0; i < m; i++) {
        int a; cin >> a; --a;
        P[a] = i;
    }
    for (int i = m; i < n; i++) {
        P[i] = i;
    }

    rotate(P.begin(), P.begin() + 1, P.end());

    P = solve(P, n - m + 1);

    rotate(P.begin(), P.begin() + m - 1, P.end());

    reverse(all(P));

    while (Q--) {
        int x; cin >> x; --x;
        cout << P[x] + 1 << '\n';
    }










    return 0;
}