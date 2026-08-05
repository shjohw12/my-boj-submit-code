#include<bits/stdc++.h>

using namespace std;

int n;
vector<int> arr;
vector<int> psum;

int getsum(int l, int r) {
    if (l > r) {
        return 0;
    }
    int ret = psum[r];
    if (l > 0) {
        ret -= psum[l - 1];
    }

    return ret;
}

void Main(int testCase) {
    cin >> n;
    arr.resize(n);
    for (auto &x: arr) {
        cin >> x;
        x *= 2;
    }
    psum = arr;
    for (int i = 1; i < n; i++) {
        psum[i] += psum[i - 1];
    }
    int d;
    cin >> d;
    d *= 2;

    int limit = max(0, getsum(0, n - 1) - d);

    int q;
    cin >> q;
    while (q--) {
        int idx;
        cin >> idx;

        --idx;
        int res = getsum(0, idx - 1) - d / 2 + getsum(idx, idx) / 2;
        res = min(res, limit);
        res = max(res, 0);

        cout << res / 2 << (res % 2 == 0 ? ".00" : ".50") << '\n';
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