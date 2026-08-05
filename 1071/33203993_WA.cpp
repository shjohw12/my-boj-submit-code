#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
constexpr ll inf = 0x3f3f3f3f3f3f3f3f;
constexpr ll minf = 0xc0c0c0c0c0c0c0c0;





signed main() {
    ios::sync_with_stdio(0); cin.tie(0);


    int n; cin >> n;
    multiset<int> se;

    for (int i = 0; i < n; i++) {
        int a; cin >> a;
        se.insert(a);
    }

    vector<int> res;

    while (sz(se)) {
        if (sz(se) == 1) {
            res.push_back(*se.begin());
            break;
        }
        auto it = se.begin();
        if (sz(res) && res.back() + 1 == *it) {
            auto jt = se.lower_bound(res.back() + 2);
            if (jt == se.end()) {
                res.push_back(*it);
                se.erase(it);
            }
            else {
                res.push_back(*jt);
                se.erase(jt);
            }
        }
        else {
            res.push_back(*it);
            se.erase(it);
        }
    }

    if (n >= 2) {
        int here = -1;
        for (int le = 0, ri = n - 2; le <= ri;) {
            int mid = (le + ri) / 2;
            set<int> se;
            for (int i = mid; i < n; i++) {
                se.insert(res[i]);
            }
            if (sz(se) == 2 && *se.begin() + 1 == *prev(se.end())) {
                here = mid;
                ri = mid - 1;
            }
            else {
                le = mid + 1;
            }
        }
        if (~here) {
            sort(res.begin() + here, res.end(), greater<int>());
        }
    }

    for (int i = 0; i < n; i++) {
        cout << res[i] << ' ';
    }
    cout << '\n';


    return 0;
}