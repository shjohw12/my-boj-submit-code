#include <bits/stdc++.h>

using namespace std;

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n;
    cin >> n;

    set<string> se;

    int res = 0;

    vector<string> arr(n);
    for (auto &x: arr) {
        cin >> x;
    }


    for (int i = 0; i < n;) {
        int j = i;
        while (j + 1 < n && arr[j + 1] != "ENTER") {
            se.insert(arr[j + 1]);
            ++j;
        }
        res += se.size();
        se.clear();
        i = j + 1;
    }

    cout << res << '\n';
    return 0;
}