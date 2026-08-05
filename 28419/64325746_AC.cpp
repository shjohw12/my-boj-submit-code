#include<bits/stdc++.h>

using namespace std;

int N;
vector<int> A;

void Main(int testCase) {
    cin >> N;
    A.resize(N);
    for (auto &x: A) {
        cin >> x;
    }
    long long ev = 0, od = 0;
    for (int i = 0; i < N; i++) {
        if (i % 2 == 0) {
            ev += A[i];
        } else {
            od += A[i];
        }
    }

    if (N == 3 && ev > od) {
        cout << -1 << '\n';
    } else {
        cout << abs(od - ev) << '\n';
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