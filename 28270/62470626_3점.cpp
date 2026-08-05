#include<bits/stdc++.h>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);


    int n;
    cin >> n;

    vector<int> cnt(n);

    vector<int> arr(n);
    for (auto &x: arr) {
        cin >> x;
    }

    vector<int> res(n);

    for (int i = 0; i < n; i++) {
        if (i == 0) {
            if (arr[i] != 1) {
                res[0] = -1;
                break;
            }
            res[0] = 1;
            cnt[0]++;
        } else {
            if (arr[i] > arr[i - 1] + 1) {
                res[0] = -1;
                break;
            }

            if (arr[i] < arr[i - 1]) {
                for (int j = arr[i] + 1; j <= arr[i - 1]; j++) {
                    cnt[j - 1] = 0;
                }
            }
            res[i] = (cnt[arr[i] - 1]++) + 1;
        }
    }

    if (res[0] == -1) {
        cout << -1 << '\n';
    } else {
        for (auto x: res) {
            cout << x << ' ';
        }
        cout << '\n';
    }


    return 0;
}