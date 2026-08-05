#include<bits/stdc++.h>

using namespace std;

void Main(int testCase) {
    long long N, K;
    cin >> N >> K;
    long long g = gcd(N, K);
    N /= g;
    K /= g;
    K = min(K, N - K);
    cout << N * (K - 1) << '\n';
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