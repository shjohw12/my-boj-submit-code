#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;



vector<int> solve(vector<int> a, int b) {
    if (b == 1) {
        return a;
    }

    return solve(solve(a, b / 2), b - b / 2);
}



signed main() {
    ios::sync_with_stdio(0); cin.tie(0);


    int n, m, Q; cin >> n >> m >> Q;
    vector<int> P(n);
    for (int i = 0; i < m; i++) {
        cin >> P[i]; --P[i];
    }
    for (int i = m; i < n; i++) {
        P[i] = i;
    }

    rotate(P.begin(), P.begin() + 1, P.end());

    P = solve(P, n - m + 1);

    rotate(P.begin(), P.begin() + m - 1, P.end());

    while (Q--) {
        int x; cin >> x; --x;
        cout << P[x] + 1 << '\n';
    }










    return 0;
}