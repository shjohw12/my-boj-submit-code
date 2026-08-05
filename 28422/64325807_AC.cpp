#include<bits/stdc++.h>
 
using namespace std;
 
int N;
int A[100100];
int dp[100100];
 
void Main(int testCase) {
    cin >> N;
    for (int i = 1; i <= N; i++) {
        cin >> A[i];
    }
    memset(dp, -1, sizeof(dp));
    dp[0] = dp[N] = 0;
    for (int i = 1; i <= N; i++) {
        if (i - 2 >= 0 && dp[i - 2] != -1) {
            dp[i] = max(dp[i], dp[i - 2] + __builtin_popcount(A[i - 1] ^ A[i]));
        }
        if (i - 3 >= 0 && dp[i - 3] != -1) {
            dp[i] = max(dp[i], dp[i - 3] + __builtin_popcount(A[i - 2] ^ A[i - 1] ^ A[i]));
        }
    }
 
    cout << dp[N] << '\n';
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