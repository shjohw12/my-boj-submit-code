#include<bits/stdc++.h>

using namespace std;

int N, k;
vector<int> arr;

void Main(int testCase) {
    cin >> N >> k;
    arr.resize(N);
    for (auto &x: arr) {
        cin >> x;
    }


    std::sort(arr.begin(), arr.end(), greater<int>());
    cout << arr[k - 1] << '\n';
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