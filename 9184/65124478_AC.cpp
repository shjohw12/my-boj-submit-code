#include<bits/stdc++.h>

using namespace std;

int dp[25][25][25];

int w(int a, int b, int c) {
    if (a <= 0 or b <= 0 or c <= 0) {
        return 1;
    }
    if (a > 20 or b > 20 or c > 20) {
        return w(20, 20, 20);
    }
    if (dp[a][b][c] != -1) {
        return dp[a][b][c];
    }
    if (a < b and b < c) {
        return dp[a][b][c] = w(a, b, c - 1) + w(a, b - 1, c - 1) - w(a, b - 1, c);
    }
    return dp[a][b][c] = w(a - 1, b, c) + w(a - 1, b - 1, c) + w(a - 1, b, c - 1) - w(a - 1, b - 1, c - 1);
}

void Main(int testCase) {
    memset(dp, -1, sizeof(dp));

    while (1) {
        int a, b, c;
        scanf("%d %d %d", &a, &b, &c);
        if (a == -1 && b == -1 && c == -1) {
            break;
        }
        printf("w(%d, %d, %d) = %d\n", a, b, c, w(a, b, c));
    }
}

int main() {
#ifdef LOCAL
    freopen("01.in", "r", stdin);
#endif

//    ios::sync_with_stdio(false);
//    cin.tie(nullptr);
    cout << fixed << setprecision(20);

    int TestCase = 1;
//    cin >> TestCase;
    for (int testCase = 0; testCase < TestCase; testCase++) {
        Main(testCase);
    }

    return 0;
}