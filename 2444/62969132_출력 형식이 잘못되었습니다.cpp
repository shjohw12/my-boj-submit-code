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

    for (int i = 1; i <= 2 * n - 1; i++) {
        int t = abs(n - i);
        for (int j = 0; j < t; j++) {
            cout << " ";
        }
        for (int j = 0; j < 2 * n - 1 - 2 * t; j++) {
            cout << "*";
        }
        for (int j = 0; j < t; j++) {
            cout << " ";
        }
        cout << '\n';
    }
    return 0;
}