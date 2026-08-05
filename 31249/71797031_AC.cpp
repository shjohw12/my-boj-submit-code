#include <bits/stdc++.h>

#define int ll
using namespace std;
using ll = long long;


signed main() {
#ifdef LOCAL
    freopen("input.txt", "r", stdin);
#endif
    ios::sync_with_stdio(0);
    cin.tie(0);

    int T;
    cin >> T;
    while (T--) {
        int n, m;
        cin >> n >> m;
        if (n > m) {
            swap(n, m);
        }
        if (n == m) {
            cout << n << ' ' << 3 << '\n';
        } else if (m <= 2 * n) {
            cout << n << ' ' << 7 << '\n';
        } else {
            int x = m - (n + 1);
            int res = 2 * x + 3;

            m -= n + 1;
            x = max(0LL, m - (n + 1));
            res = min(res, 2 * x + 3 + 4);
            cout << n + 1 << ' ' << res << '\n';
        }
    }


    return 0;
}