#include<bits/stdc++.h>

using namespace std;

void Main(int testCase) {
    int N;
    cin >> N;

    for (int i = 0; i < N; i++) {
        cout << 2 * i + 1 << ' ';
    }

    cout << '\n';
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