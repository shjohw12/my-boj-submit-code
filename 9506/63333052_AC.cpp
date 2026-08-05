#include<bits/stdc++.h>

using namespace std;


int dp[100100];
vector<int> d[100100];

int main() {
#ifdef LOCAL
    freopen("input.txt", "r", stdin);
#endif

    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    for (int i = 1; i <= 100'000; i++) {
        for (int j = i + i; j <= 100'000; j += i) {
            dp[j] += i;
            d[j].push_back(i);
        }
    }

    while (1) {
        int n;
        cin >> n;
        if (n == -1) {
            break;
        }
        if (dp[n] == n) {
            cout << n << " = ";
            for (int i = 0; i < (int) (d[n]).size(); i++) {
                cout << d[n][i];
                if (i != (int) (d[n]).size() - 1) {
                    cout << " + ";
                }
            }
        } else {
            cout << n << " is NOT perfect.";
        }
        cout << '\n';
    }
    return 0;
}