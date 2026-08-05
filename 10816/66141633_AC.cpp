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
        cout << upper_bound((arr).begin(), (arr).end(), x) - lower_bound((arr).begin(), (arr).end(), x) << ' ';
    }
    cout << "\n";
    return 0;
}
