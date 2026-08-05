#include<bits/stdc++.h>

using namespace std;

int main() {
#ifdef LOCAL
    freopen("input.txt", "r", stdin);
#endif

    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, T;
    cin >> n >> T;

    vector<int> arr(n);
    for (auto &x: arr) {
        cin >> x;
    }

    sort((arr).begin(), (arr).end());

    int res = n;

    vector<int> ends;

    auto solve = [&](int limit) -> bool {
        ends.clear();

        for (auto x: arr) {
            if ((int) (ends).size() < limit) {
                ends.push_back(max(x, T));
            } else {
                int start = ends[ends.size() - limit] + 1;
                if (start > x) {
                    return false;
                }
                if (start + T - 1 < x) {
                    start = x - T + 1;
                }
                start = max(start, 1);
                ends.push_back(start + T - 1);
            }
        }

        return true;
    };

    for (int le = 1, ri = n - 1; le <= ri;) {
        int mid = (le + ri) / 2;

        if (solve(mid)) {
            res = mid;
            ri = mid - 1;
        } else {
            le = mid + 1;
        }
    }

    cout << res << '\n';


    return 0;
}