#include <bits/stdc++.h>

using namespace std;

int main() {
#ifdef LOCAL
    freopen("output.txt", "w", stdout);
#endif

    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    priority_queue<int> q;

    while (n--) {
        int x;
        cin >> x;

        if (x == 0) {
            if (q.empty()) {
                cout << 0 << '\n';
            } else {
                cout << q.top() << '\n';
                q.pop();
            }
        } else {
            q.push(x);
        }
    }


    return 0;
}
