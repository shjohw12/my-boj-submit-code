#include<bits/stdc++.h>

using namespace std;

void Main(int testCase) {
    int a, b, c, d, e;
    cin >> a >> b >> c >> d >> e;
    int A = a * d * d - a * d;
    int B = 2 * a * d * e;
    int C = a * e * e + b * e + c - c * d - e;

    if (A == 0) {
        if (B == 0) {
            cout << (C == 0 ? "Nice" : "Head on") << '\n';
        } else {
            cout << "Remember my character" << '\n';
        }
    } else {
        int x = B * B - 4 * A * C;
        if (x == 0) {
            cout << "Remember my character" << '\n';
        } else {
            cout << (x > 0 ? "Go ahead" : "Head on") << '\n';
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
    for (int testCase = 0; testCase < TestCase; testCase++) {
        Main(testCase);
    }

    return 0;
}