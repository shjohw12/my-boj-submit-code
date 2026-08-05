#include<bits/stdc++.h>

using namespace std;

int N;
vector<array<int, 3>> arr;
vector<array<int, 3>> dp;

void Main(int testCase) {
    cin >> N;
    arr.resize(N);
    dp.resize(N);
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < 3; j++) {
            cin >> arr[i][j];
        }
    }

    dp[0][0] = arr[0][0];
    dp[0][1] = arr[0][1];
    dp[0][2] = arr[0][2];


    for (int i = 1; i < N; i++) {
        for (int j = 0; j < 3; j++) {
            dp[i][j] = int(1e9);
            for (int k = 0; k < 3; k++) {
                if (k == j) {
                    continue;
                }
                dp[i][j] = min(dp[i][j], dp[i - 1][k] + arr[i][j]);
            }
        }
    }

    cout << *min_element((dp[N - 1]).begin(), (dp[N - 1]).end()) << '\n';
}

int main() {
#ifdef LOCAL
    freopen("01.in", "r", stdin);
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