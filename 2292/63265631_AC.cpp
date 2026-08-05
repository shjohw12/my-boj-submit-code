#include<bits/stdc++.h>

using namespace std;

int main() {
#ifdef LOCAL
    freopen("input.txt", "r", stdin);
#endif

    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    --n;

    if (n == 0) {
        cout << 1 << '\n';
    } else {
        for (int i = 1;; i++) {
            if (3 * i * (i - 1) < n && n <= 3 * i * (i + 1)) {
                cout << i + 1 << '\n';
                break;
            }
        }
    }
    return 0;
}