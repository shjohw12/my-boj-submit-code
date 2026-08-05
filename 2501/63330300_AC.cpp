#include<bits/stdc++.h>

using namespace std;

int main() {
#ifdef LOCAL
    freopen("input.txt", "r", stdin);
#endif

    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;

    for (int i = 1; i <= n; i++) {
        if (n % i == 0) {
            --k;
            if (k == 0) {
                cout << i << '\n';
                return 0;
            }
        }
    }

    cout << 0 << '\n';
    return 0;
}