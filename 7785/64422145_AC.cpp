#include <bits/stdc++.h>

using namespace std;


int main() {
    set<string> se;
    int n;
    cin >> n;
    while (n--) {
        string a, b;
        cin >> a >> b;
        if (b == "enter") {
            se.insert(a);
        } else {
            se.erase(a);
        }
    }

    vector<string> res;

    for (auto x: se) {
        res.push_back(x);
    }

    reverse(res.begin(), res.end());

    for (auto x: res) {
        cout << x << '\n';
    }

    return 0;
}