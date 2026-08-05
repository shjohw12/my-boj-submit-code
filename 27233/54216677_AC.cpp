#include<bits/stdc++.h>
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;


int main() {
    int n; cin >> n;
    vector<int> arr(n);
    for (auto& x : arr) {
        cin >> x;
        --x;
    }

    vector<pair<int, int>> res;

    // int TEST = 5;

    while (sz(res) <= n - 1) {
        // --TEST;
        // if (TEST == 0) {
        //     break;
        // }
        // for (auto x : arr) {
        //     cout << x << ' ';
        // }
        // cout << '\n';
        // cout << "**************\n";

        if (is_sorted(all(arr))) {
            break;
        }

        bool flag = false;

        if (arr[0] == 0 && arr[n - 1] == n - 1) {
            flag = true;
            int L = -1, R = -1;
            for (int i = 0; i < n; i++) {
                if (arr[i] != arr[0] + i) {
                    L = i;
                    break;
                }
            }

            for (int i = n - 1, j = 0; i >= 0; i--, j++) {
                if (arr[i] != arr[n - 1] - j) {
                    R = i;
                    break;
                }
            }

            bool fuck = false;

            for (int i = L; i < R; i++) {
                if (arr[i] > arr[i + 1]) {
                    fuck = true;
                    res.emplace_back(i, -1);
                    break;
                }
            }

            assert(fuck);
        }

        if (flag == false) {

            // 맨 뒤에서 연속된 것들
            if (arr.back() != n - 1) {
                int idx = -1;
                int idx2 = -1;
                int idx3 = -1;
                for (int i = n - 1, j = 0; i >= 0; i--, j++) {
                    if (arr[i] != arr.back() - j) {
                        break;
                    }
                    idx = i;
                }

                for (int i = 0; i < n; i++) {
                    if (arr[i] == arr.back() + 1) {
                        idx2 = i;
                        idx3 = i;
                        for (int j = i; j < n; j++) {
                            if (j - i != arr[j] - arr[i]) {
                                break;
                            }
                            idx3 = j;
                        }
                        break;
                    }
                }

                // cout << idx << ' ' << idx2 << ' ' << idx3 << endl;

                // 2번
                if (idx2 == 0) {
                    res.emplace_back(idx - 1, -1);
                }
                else {
                    res.emplace_back(idx2 - 1, idx - 1);
                }
            }
            else {
                int idx = -1;
                int idx2 = -1;
                int idx3 = -1;
                for (int i = 0; i < n; i++) {
                    if (arr[i] != arr[0] + i) {
                        break;
                    }
                    idx = i;
                }

                for (int i = 0; i < n; i++) {
                    if (arr[i] == arr[0] - 1) {
                        idx2 = i;
                        idx3 = i;
                        for (int j = i; j >= 0; j--) {
                            if (j - i != arr[j] - arr[i]) {
                                break;
                            }
                            idx2 = j;
                        }
                        break;
                    }
                }


                if (idx3 != n - 1) {
                    res.emplace_back(idx2 - 1, idx3);
                }
                else {
                    res.emplace_back(idx2 - 1, -1);
                }
            }

        }


        vector<int> arr_nxt;
        arr_nxt.reserve(n);

        if (res.back().second == -1) {
            for (int i = res.back().first + 1; i < n; i++) {
                arr_nxt.push_back(arr[i]);
            }
            for (int i = 0; i <= res.back().first; i++) {
                arr_nxt.push_back(arr[i]);
            }
        }
        else {
            for (int i = res.back().second + 1; i < n; i++) {
                arr_nxt.push_back(arr[i]);
            }
            for (int i = res.back().first + 1; i <= res.back().second; i++) {
                arr_nxt.push_back(arr[i]);
            }
            for (int i = 0; i <= res.back().first; i++) {
                arr_nxt.push_back(arr[i]);
            }
        }


        swap(arr, arr_nxt);
    }


    if (sz(res) >= n) {
        cout << -1 << '\n';
        return 0;
    }

    cout << sz(res) << '\n';
    // for (int idx = 0; idx < sz(res); idx++) {
    //     int i = res[idx].first;
    //     int j = res[idx].second;
    //     if (j == -1) {
    //         cout << 2 << ' ' << i + 1 << '\n';
    //     }
    //     else {
    //         cout << 3 << ' ' << i + 1 << ' ' << j + 1 << '\n';
    //     }
    // }

    reverse(all(res));
    for (int idx = 0; idx < sz(res); idx++) {
        int i = res[idx].first;
        int j = res[idx].second;
        if (j == -1) {
            cout << 2 << ' ' << n - 1 - i << '\n';
        }
        else {
            cout << 3 << ' ' << n - 1 - j << ' ' << n - 1 - i << '\n';
        }
    }



    return 0;
}