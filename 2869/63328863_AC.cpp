#include<bits/stdc++.h>

using namespace std;

int main() {
#ifdef LOCAL
    freopen("input.txt", "r", stdin);
#endif

    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int a, b, v;
    cin >> a >> b >> v;

    int here = 1;

    for (int le = 2, ri = 1e9; le <= ri;) {
        int mid = (le + ri) / 2;
        if ((long long) (mid - 2) * (a - b) + a < v && v <= (long long) (mid - 1) * (a - b) + a) {
            here = mid;
            break;
        }
        if (!((long long) (mid - 2) * (a - b) + a < v)) {
            ri = mid - 1;
        } else {
            le = mid + 1;
        }
    }

    cout << here << '\n';

    return 0;
}