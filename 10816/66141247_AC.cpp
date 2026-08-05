#include <bits/stdc++.h>

using namespace std;

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    int N;
    cin >> N;
    vector<int> arr(N);
    for (int i = 0; i < N; i++) {
        cin >> arr[i];
    }

    sort((arr).begin(), (arr).end());

    int M;
    cin >> M;
    while (M--) {
        int x;
        cin >> x;
        // 0 ~ N-1
        // x보다 크면서 가장 작은 인덱스
        int R = N;
        int le = 0, ri = N - 1;
        while (le <= ri) {
            int mid = (le + ri) / 2;
            // 0 ~ mid
            if (arr[mid] > x) {
                R = mid;
                ri = mid - 1;
            } else {
                // mid + 1 ~ N-1
                le = mid + 1;
            }
        }

        // 1 2 3 3 4 5
        // R - L - 1

        // x보다 작으면서 가장 큰 인덱스
        int L = -1;
        le = 0, ri = N - 1;
        while (le <= ri) {
            int mid = (le + ri) / 2;
            // mid ~ N-1
            if (arr[mid] < x) {
                L = mid;
                le = mid + 1;
            } else {
                // 0~mid-1
                ri = mid - 1;
            }
        }

        cout << R - L - 1 << ' ';
    }
    cout << "\n";
    return 0;
}
