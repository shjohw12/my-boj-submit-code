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
//    cout << (1LL << 60) << endl;
//    cout << int(1e18) << endl;
    cin >> T;
    while (T--) {
        int N, K;
        cin >> N >> K;
        if (K > 60) {
            cout << 0 << '\n';
            continue;
        }

        int b = 1LL << K;
        int c = b << 1;

        cout << (N / b) - (N / c) << '\n';

//        int toggle = 1;
//        int res = 0;
//        while (b <= N) {
//            if (toggle) {
//                res += N / b;
//            } else {
//                res -= N / b;
//            }
//
//            toggle ^= 1;
//            b <<= 1;
//        }
//
//        cout << res << '\n';
    }


    return 0;
}