#include<bits/stdc++.h>

using namespace std;

void Main(int testCase) {
    int N;
    cin >> N;

    vector<int> arr(N);
    for (auto &x: arr) {
        cin >> x;
    }

    if (N == 2) {
        cout << *min_element((arr).begin(), (arr).end()) << '\n';
    } else {
        int res = 0;
        for (int i = 0; i < N - 2; i++) {
            vector<int> v = {arr[i], arr[i + 1], arr[i + 2]};
            sort((v).begin(), (v).end());
            res = max(res, v[1]);
        }
        cout << res << '\n';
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
    for (int testCase = 0; testCase < TestCase; testCase++) {
        Main(testCase);
    }

    return 0;
}