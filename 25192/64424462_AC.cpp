#include <bits/stdc++.h>

using namespace std;

int main() {
    int n;
    cin >> n;

    set<string> se;

    int res = 0;

    while (n--) {
        string s;
        cin >> s;
        if (s == "ENTER") {
            res += se.size();
            se.clear();
        } else {
            se.insert(s);
        }
    }

    res += se.size();

    cout << res << '\n';

    return 0;
}