#include<bits/stdc++.h>

using namespace std;

void Pre() {}

string f(int n) {
    if (n == 1) {
        return "-";
    }
    string r = f(n / 3);
    return r + string(n / 3, ' ') + r;
}

void Main(int testCase) {
    int n;
    while (cin >> n) {
        int x = 1;
        for (int i = 0; i < n; i++) {
            x *= 3;
        }
        cout << f(x) << '\n';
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