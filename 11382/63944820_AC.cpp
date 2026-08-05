#include<bits/stdc++.h>

using namespace std;

void Main(int testCase) {
    long long a, b, c;
    cin >> a >> b >> c;

    cout << a + b + c << '\n';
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