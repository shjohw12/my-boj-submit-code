#include<bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    long long N;
    cin >> N;
    long long xa, ya;
    cin >> xa >> ya;
    long long xb, yb;
    cin >> xb >> yb;

    xa = 2 * xa + 1;
    ya = 2 * ya + 1;

    xb = 2 * xb + 1;
    yb = 2 * yb + 1;

    long long res = N * (N + 1) / 2;
    res *= res;

    if (xa == xb) {
        if (ya > yb) {
            swap(ya, yb);
        }

        int cnt = 0;

        for (int i = max(0LL, ya + 1); i < min(2 * N + 1, yb); i += 2) {
            ++cnt;
        }

        res += cnt * (cnt - 1) / 2 * (N + 1);

    }
    else if (ya == yb) {
        if (xa > xb) {
            swap(xa, xb);
        }

        int cnt = 0;

        for (int i = max(0LL, xa + 1); i < min(2 * N + 1, xb); i += 2) {
            ++cnt;
        }

        res += cnt * (cnt - 1) / 2 * (N + 1);
    }


    cout << res << '\n';






    return 0;
}