#include<bits/stdc++.h>

using namespace std;

int N;

void Main(int testCase) {
    cin >> N;
    int res = 0;
    for (int i = 0; i < N; i++) {
        array<int, 2> rn;
        array<int, 5> tr;
        for (auto &x: rn) {
            cin >> x;
        }
        for (auto &x: tr) {
            cin >> x;
        }
        sort((rn).begin(), (rn).end());
        sort((tr).begin(), (tr).end());
        res = max(res, rn[1] + tr[3] + tr[4]);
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