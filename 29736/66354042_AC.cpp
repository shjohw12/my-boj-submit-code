#include<bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    int A, B, K, X; cin >> A >> B >> K >> X;

    int cnt = 0;

    for (int i = A; i <= B; i++) {
        if (abs(i - K) <= X) {
            ++cnt;
        }
    }

    if (cnt == 0) {
        cout << "IMPOSSIBLE" << '\n';
    }
    else {
        cout << cnt << '\n';
    }


    return 0;
}