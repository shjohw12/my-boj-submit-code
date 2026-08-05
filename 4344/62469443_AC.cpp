#include<bits/stdc++.h>

using namespace std;

int main() {
#ifdef LOCAL
    freopen("input.txt", "r", stdin);
#endif

    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int TC;
    cin >> TC;

    while (TC--) {
        int n;
        cin >> n;
        vector<int> arr(n);
        for (auto &x: arr) {
            cin >> x;
        }

        int sum = accumulate((arr).begin(), (arr).end(), 0);

        int above = 0;

        for (auto x: arr) {
            if (x * n > sum) {
                ++above;
            }
        }

        int rat = above * 1000000 / n;
        int r = rat % 10;
        rat /= 10;
        if (r >= 5) {
            ++rat;
        }


        int head = rat / 1000;
        int tail = rat % 1000;


        string s = to_string(tail);
        reverse((s).begin(), (s).end());
        while ((int) (s).size() < 3) {
            s.push_back('0');
        }
        reverse((s).begin(), (s).end());


        cout << head << '.' << s << '%' << '\n';
    }

    return 0;
}