#include<bits/stdc++.h>

using namespace std;

int N, K;
int arr[100100];
int psum[100100];

void Main(int testCase) {
    cin >> N >> K;
    for (int i = 0; i < N; i++) {
        cin >> arr[i];
        psum[i] = arr[i];
    }
    for (int i = 1; i < N; i++) {
        psum[i] += psum[i - 1];
    }

    int res = -1e9;


    for (int i = 0; i < N; i++) {
        if (i + K - 1 >= N) {
            break;
        }
        // i ~ i + K - 1
        if (i == 0) {
            res = max(res, psum[i + K - 1]);
        } else {
            res = max(res, psum[i + K - 1] - psum[i - 1]);
        }
    }

    cout << res << '\n';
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