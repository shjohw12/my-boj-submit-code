#include<bits/stdc++.h>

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
        int le = 0, ri = N - 1;

        int res = 0;

        while (le <= ri) {
            int mid = (le + ri) / 2;
            if (arr[mid] == x) {
                res = 1;
                break;
            }
            if (arr[mid] > x) {
                ri = mid - 1;
            } else {
                le = mid + 1;
            }
        }

        cout << res << '\n';
    }
}