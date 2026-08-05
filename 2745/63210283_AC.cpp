#include<bits/stdc++.h>

using namespace std;

int main() {
#ifdef LOCAL
    freopen("input.txt", "r", stdin);
#endif

    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    int b;

    cin >> s >> b;

    reverse((s).begin(), (s).end());

    int x = 1;

    int res = 0;
    for (int i = 0; i < (int) (s).size(); i++) {
        int cur;
        if (s[i] >= 'A' && s[i] <= 'Z') {
            cur = s[i] - 'A' + 10;
        } else {
            cur = s[i] - '0';
        }

        res += x * cur;

        x *= b;
    }

    cout << res << '\n';
    return 0;
}