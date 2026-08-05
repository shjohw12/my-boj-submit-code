#include<bits/extc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using namespace __gnu_pbds;
using ll = long long;

template<typename T>
using ordered_set = tree<T, null_type, less<T>, rb_tree_tag, tree_order_statistics_node_update>;



signed main() {
    int n, k; cin >> n >> k;

    vector<int> arr(n);
    for (auto& x : arr) {
        cin >> x;
        --x;
    }

    vector<int> inv(n);
    for (int i = 0; i < n; i++) {
        inv[arr[i]] = i;
    }

    int res = 1e18;

    ordered_set<pair<int, int>> se;

    for (int l = 0, r = -1, v = 0;; l++) {
        while (r - l + 1 < k) {
            ++r;
            int cv = arr[r];
            se.insert(pair<int, int>(cv, inv[cv]));
            int ord = se.order_of_key(pair<int, int>(cv, inv[cv]));
            if (ord > 0) {
                auto it = se.find_by_order(ord - 1);
                v += abs(inv[cv] - (it->second));
            }
            if (ord < sz(se) - 1) {
                auto it = se.find_by_order(ord + 1);
                v += abs(inv[cv] - (it->second));
            }
            if (ord > 0 && ord < sz(se) - 1) {
                auto it = se.find_by_order(ord - 1);
                auto jt = se.find_by_order(ord + 1);
                v -= abs((it->second) - (jt->second));
            }
        }

        // auto ss = se;
        // while (sz(ss) > 0) {
        //     auto it = ss.begin();
        //     cout << it->first << ' ' << it->second << endl;
        //     ss.erase(ss.begin());
        // }

        res = min(res, v);

        if (r == n - 1) {
            break;
        }

        int cv = arr[l];
        int ord = se.order_of_key(pair<int, int>(cv, inv[cv]));
        if (ord > 0) {
            auto it = se.find_by_order(ord - 1);
            // cout << abs(inv[cv] - (it->second)) << endl;
            v -= abs(inv[cv] - (it->second));
        }
        if (ord < sz(se) - 1) {
            auto it = se.find_by_order(ord + 1);
            v -= abs(inv[cv] - (it->second));
        }
        if (ord > 0 && ord < sz(se) - 1) {
            auto it = se.find_by_order(ord - 1);
            auto jt = se.find_by_order(ord + 1);
            v += abs((it->second) - (jt->second));
        }
        se.erase(pair<int, int>(cv, inv[cv]));
    }




    cout << res << '\n';

    return 0;
}