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

    int x = 2;
    for (int i = 0; i < n; i++) {
        x += x - 1;
    }

    cout << x * x << '\n';

    return 0;
}