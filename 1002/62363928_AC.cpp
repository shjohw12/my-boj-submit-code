#include<bits/stdc++.h>

using namespace std;

int d2(int x1, int x2, int y1, int y2) {
    return (x1 - x2) * (x1 - x2) + (y1 - y2) * (y1 - y2);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int TC;
    cin >> TC;
    while (TC--) {
        int x1, y1, r1;
        cin >> x1 >> y1 >> r1;
        int x2, y2, r2;
        cin >> x2 >> y2 >> r2;

        if (x1 == x2 && y1 == y2) {
            if (r1 == r2) {
                cout << (r1 == 0 ? 1 : -1) << '\n';
            } else {
                cout << 0 << '\n';
            }
        } else {
            int rr = (r1 + r2) * (r1 + r2);
            int dd = d2(x1, x2, y1, y2);

            if (dd > rr) {
                cout << 0 << '\n';
            } else if (dd == rr) {
                cout << 1 << '\n';
            } else {
                int rrr = max(r1, r2) - min(r1, r2);
                rrr = rrr * rrr;

                if (dd > rrr) {
                    cout << 2 << '\n';
                } else if (dd == rrr) {
                    cout << 1 << '\n';
                } else {
                    cout << 0 << '\n';
                }
            }

        }
    }
    return 0;
}