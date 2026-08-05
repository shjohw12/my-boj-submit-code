#include<bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    int N, M; cin >> N >> M;
    vector<long long> arr(N);
    for (auto &x : arr) {
        cin >> x;
    }

    long long res = 0;

    vector<long long> ge(N - 1);

    for (int i = 0; i < N - 1; i++) {
        long long g = arr[i + 1] - arr[i];
        res += g;
        ge[i] = g;
    }

    auto pre = ge;
    for (int i = 1; i < N - 1; i++) {
        pre[i] += pre[i - 1];
    }
    auto suf = ge;
    for (int i = N - 3; i >= 0; i--) {
        suf[i] += suf[i + 1];
    }

    multiset<long long> se;
    se.insert(0);

    int idx = -1;

    for (int i = N - 2, j = 0; j < M; i--, j++) {
        idx = i;
        se.insert(suf[i]);
    }

    long long res2 = res;

    // 왼쪽에서 i개, 오른쪽에서 M-i 개
    for (int i = -1; i < M; i++) {
        long long s = 0;
        if (i >= 0) {
            s += pre[i];
        }

        s += *se.begin();


        if (idx <= int(suf.size()) - 1) {
            auto it = se.find(suf[idx]);
            if (it != se.end()) {
                se.erase(it);
            }
            ++idx;
        }

        res2 = max(res2, res - s);
    }

    // 최대 M개


    cout << res2 << '\n';



    return 0;
}