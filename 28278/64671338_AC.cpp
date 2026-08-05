#include<bits/stdc++.h>

using namespace std;

void Pre() {}

int n;
stack<int> s;

void Main(int testCase) {
    cin >> n;
    while (n--) {
        int t;
        cin >> t;
        if (t == 1) {
            int x;
            cin >> x;
            s.push(x);
        } else if (t == 2) {
            if (s.empty()) {
                cout << -1 << '\n';
            } else {
                cout << s.top() << '\n';
                s.pop();
            }
        } else if (t == 3) {
            cout << s.size() << '\n';
        } else if (t == 4) {
            cout << (s.empty() ? 1 : 0) << '\n';
        } else {
            if (s.empty()) {
                cout << -1 << '\n';
            } else {
                cout << s.top() << '\n';
            }
        }
    }
}

int main() {
#ifdef LOCAL
    freopen("input.txt", "r", stdin);
#endif

    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << fixed << setprecision(20);

    int TestCase = 1;
//    cin >> TestCase;
    Pre();
    for (int testCase = 0; testCase < TestCase; testCase++) {
        Main(testCase);
    }

    return 0;
}