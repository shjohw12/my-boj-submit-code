#include<bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    int T; cin >> T;
    while (T--) {
        long long N; cin >> N;
        long long res = 1;
        for (long long le = 2, ri = 1e9; le <= ri;) {
            long long mid = (le + ri) / 2;

            long long K = (mid - 1);

            if (N * (N + 1) >= 2 * K * (K + 1)) {
                res = mid;
                le = mid + 1;
            }
            else {
                ri = mid - 1;
            }
        }

        cout << res << '\n';
    }


    return 0;
}