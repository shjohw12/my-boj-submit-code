#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;







signed main() {
    ios::sync_with_stdio(0); cin.tie(0);



    int TC; cin >> TC;

    while (TC--) {
        int n, K; cin >> n >> K;
        vector<int> a(n);
        for (auto &i : a) {
            cin >> i;
        }
        int sum = accumulate(all(a), 0LL);

        multiset<int, greater<int>> se(all(a));

        int res = 0;


        while (sz(se)) {
            if (K >= sum) {
                break;
            }

            auto it = se.lower_bound(K);
            if (it == se.end()) {
                res = -1;
                break;
            }

            ++res;
            K += *it;
            sum -= *it;
            se.erase(it);
        }


        cout << res << '\n';
    }






    return 0;
}