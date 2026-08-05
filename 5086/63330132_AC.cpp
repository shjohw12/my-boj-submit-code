#include<bits/stdc++.h>

using namespace std;

int main() {
#ifdef LOCAL
    freopen("input.txt", "r", stdin);
#endif

    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    while (1) {
        int a, b;
        cin >> a >> b;
        if (a == 0 && b == 0) {
            break;
        }

        if (b % a == 0) {
            cout << "factor";
        } else if (a % b == 0) {
            cout << "multiple";
        } else {
            cout << "neither";
        }
        cout << '\n';
    }

    return 0;
}