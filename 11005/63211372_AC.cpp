#include<bits/stdc++.h>

using namespace std;

int main() {
#ifdef LOCAL
    freopen("input.txt", "r", stdin);
#endif

    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, b;
    cin >> n >> b;

    string res;
    while (n > 0) {
        int r = n % b;
        if (r >= 10) {
            res.push_back(r - 10 + 'A');
        } else {
            res.push_back(r + '0');
        }

        n /= b;
    }

    reverse((res).begin(), (res).end());

    cout << res << '\n';
    return 0;
}