#include<bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    int TC;
    cin >> TC;
    for (int tc = 0; tc < TC; tc++) {
        cout << "Case #" << tc + 1 << ": ";
        int n;
        cin >> n;
        if (n <= 25) {
            cout << "World Finals" << '\n';
        }
        else if (n <= 1000) {
            cout << "Round 3" << '\n';
        }
        else if (n <= 4500) {
            cout << "Round 2" << '\n';
        }
        else {
            cout << "Round 1" << '\n';
        }
    }


    return 0;
}