#include<bits/stdc++.h>
using namespace std;

using pi = pair<int, int>;

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n; cin >> n;
    vector<pi> A(n);
    vector<int> xzip(n), yzip(n);
    for (int i = 0; i < n; i++) {
        cin >> A[i].first >> A[i].second;
        xzip[i] = A[i].first;
        yzip[i] = A[i].second;
    }

    sort(xzip.begin(), xzip.end());
    xzip.erase(unique(xzip.begin(), xzip.end()), xzip.end());
    sort(yzip.begin(), yzip.end());
    yzip.erase(unique(yzip.begin(), yzip.end()), yzip.end());

    vector<int> ximos(int(xzip.size()));
    vector<int> yimos(int(yzip.size()));

    for (int i = 0; i < n; i++) {
        int j = i == n - 1 ? 0 : i + 1;
        // 수직선
        if (A[i].first == A[j].first) {
            int l = A[i].second, r = A[j].second;
            l = lower_bound(yzip.begin(), yzip.end(), l) - yzip.begin();
            r = lower_bound(yzip.begin(), yzip.end(), r) - yzip.begin();
            if (l > r) {
                swap(l, r);
            }
            ++yimos[l];
            --yimos[r];
        }
        // 수평선
        else {
            int l = A[i].first, r = A[j].first;
            l = lower_bound(xzip.begin(), xzip.end(), l) - xzip.begin();
            r = lower_bound(xzip.begin(), xzip.end(), r) - xzip.begin();
            if (l > r) {
                swap(l, r);
            }
            ++ximos[l];
            --ximos[r];
        }
    }

    for (int i = 1; i < int(ximos.size()); i++) {
        ximos[i] += ximos[i - 1];
    }
    for (int i = 1; i < int(yimos.size()); i++) {
        yimos[i] += yimos[i - 1];
    }

    cout << max(*max_element(ximos.begin(), ximos.end()), *max_element(yimos.begin(), yimos.end())) << '\n';

    return 0;
}