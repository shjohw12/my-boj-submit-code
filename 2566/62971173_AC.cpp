#include<bits/stdc++.h>

using namespace std;

int main() {
#ifdef LOCAL
    freopen("input.txt", "r", stdin);
#endif

    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int r = 0, c = 0;
    int mx = 0;

    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            int x;
            cin >> x;
            if (x > mx) {
                mx = x;
                r = i;
                c = j;
            }
        }
    }

    cout << mx << '\n';
    cout << r + 1 << ' ' << c + 1 << '\n';

    return 0;
}