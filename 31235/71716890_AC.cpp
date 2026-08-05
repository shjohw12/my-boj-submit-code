#include<bits/stdc++.h>

using namespace std;

void Main(int testCase) {
    int N;
    cin >> N;
    vector<int> arr(N);
    for (auto &x: arr) {
        cin >> x;
    }

    int res = 1;

    int mx = arr[0];
    int mx_idx = 0;

    for (int i = 1; i < N; i++) {
        if (mx <= arr[i]) {
            mx = arr[i];
            mx_idx = i;
        } else {
            res = max(res, i - mx_idx + 1);
        }
    }


    cout << res << '\n';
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