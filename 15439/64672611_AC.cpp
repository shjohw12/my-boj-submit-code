#include<bits/stdc++.h>

using namespace std;

void Pre() {}

void Main(int testCase) {
    int N;
    cin >> N;
    cout << N * (N - 1) << '\n';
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