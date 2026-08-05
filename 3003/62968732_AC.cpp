#include<bits/stdc++.h>

using namespace std;

int main() {
#ifdef LOCAL
    freopen("input.txt", "r", stdin);
#endif

    ios::sync_with_stdio(false);
    cin.tie(nullptr);


    int chess[6] = {1, 1, 2, 2, 2, 8};

    for (int i = 0; i < 6; i++) {
        int x;
        cin >> x;
        cout << chess[i] - x << ' ';
    }

    cout << '\n';

    return 0;
}