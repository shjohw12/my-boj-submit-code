#include<bits/stdc++.h>

using namespace std;

int main() {
#ifdef LOCAL
    freopen("input.txt", "r", stdin);
#endif

    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<int> arr(3);
    for (auto &x: arr) {
        cin >> x;
    }

    if (accumulate((arr).begin(), (arr).end(), 0) != 180) {
        cout << "Error" << '\n';
    } else {
        if (arr[0] == arr[1] && arr[0] == 60) {
            cout << "Equilateral" << '\n';
        } else if (arr[0] == arr[1] || arr[0] == arr[2] || arr[1] == arr[2]) {
            cout << "Isosceles" << '\n';
        } else {
            cout << "Scalene" << '\n';
        }
    }
    return 0;
}