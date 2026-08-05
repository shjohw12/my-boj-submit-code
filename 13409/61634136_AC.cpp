#include <bits/stdc++.h>

using namespace std;


int main() {
    int n;
    cin >> n;

    vector<string> arr(n);
    for (auto &x: arr) {
        cin >> x;
    }

    int half = n / 2;

    vector<pair<long long, int>> left;
    vector<pair<long long, int>> right;

    for (int i = 0; i < n; i++) {
        long long v = 0;
        long long w = 1LL << 40;
        bool flag = false;
        for (auto x: arr[i]) {
            if (x != arr[i][0]) {
                flag = true;
            }
            if (flag) {
                w >>= 1;
            }
            v += w * (x == 'B' ? 1 : -1);
        }

        if (i < half) {
            left.emplace_back(v, int(arr[i].size()));
        } else {
            right.emplace_back(v, int(arr[i].size()));
        }
    }

    map<long long, int> left_map;
    map<long long, int> right_map;

    auto make_map = [](vector<pair<long long, int>> &arr, map<long long, int> &Map) -> void {
        int n = arr.size();

        for (int bit = 0; bit < 1 << n; bit++) {
            long long v = 0;
            int gats = 0;
            for (int i = 0; i < n; i++) {
                if (bit >> i & 1) {
                    v += arr[i].first;
                    gats += arr[i].second;
                }
            }
            Map[v] = max(Map[v], gats);
        }
    };

    make_map(left, left_map);
    make_map(right, right_map);

    int res = 0;

    for (auto [k, v]: left_map) {
        auto it = right_map.find(-k);
        if (it != right_map.end()) {
            res = max(res, v + it->second);
        }
    }

    cout << res << '\n';


    return 0;
}