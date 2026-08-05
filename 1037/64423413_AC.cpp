#include<bits/stdc++.h>

using namespace std;

void Pre() {}

void Main(int testCase) {
    int n;
    cin >> n;
    vector<int> arr(n);
    for (auto &x: arr) {
        cin >> x;
    }
    cout << *min_element((arr).begin(), (arr).end()) * *max_element((arr).begin(), (arr).end()) << '\n';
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