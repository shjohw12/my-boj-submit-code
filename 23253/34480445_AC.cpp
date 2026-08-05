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



    int n, m; cin >> n >> m;

    bool ok = 1;
    while (m--) {
        int k; cin >> k;
        vector<int> a(k);
        for (auto &i : a) {
            cin >> i;
        }
        reverse(all(a));
        if (is_sorted(all(a)) == false) {
            ok = 0;
            break;
        }
    }

    cout << (ok ? "Yes" : "No") << '\n';






    return 0;
}