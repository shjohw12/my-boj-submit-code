#include<bits/stdc++.h>

using namespace std;

int main() {
#ifdef LOCAL
    freopen("input.txt", "r", stdin);
#endif

    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int x;
    cin >> x;

    int here = 0;

    for (int i = 1;; i++) {
        if (i * (i - 1) < 2 * x && 2 * x <= i * (i + 1)) {
            here = i;
            break;
        }
    }

    int cha = x - here * (here - 1) / 2 - 1;

    if (here % 2 == 0) {
        cout << 1 + cha << '/' << here - cha << '\n';
    } else {
        cout << here - cha << '/' << 1 + cha << '\n';
    }


    return 0;
}