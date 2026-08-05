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

    int lx = 1e9, rx = -1e9, ly = 1e9, ry = -1e9;
    for (int i = 0; i < n; i++) {
        int x, y;
        cin >> x >> y;

        lx = min(lx, x);
        rx = max(rx, x);
        ly = min(ly, y);
        ry = max(ry, y);
    }

    cout << (rx - lx) * (ry - ly) << '\n';

    return 0;
}