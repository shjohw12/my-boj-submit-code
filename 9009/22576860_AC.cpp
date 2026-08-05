#include <bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;
const int inf = 1e9;

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    vector<int> fib;
    fib.pb(0); fib.pb(1);
    while (1) {
        int cur = fib[zmrl(fib)-1] + fib[zmrl(fib)-2];
        if (cur > inf) break;
        fib.pb(cur);
    }
    int TC; cin>>TC;
    for (int tc=1; tc<=TC; tc++) {
        int n; cin>>n;
        vector<int> res;
        while (n > 0) {
            auto it = upper_bound(ahen(fib), n);
            res.pb(*--it);
            n -= *it;
        }
        reverse(ahen(res));
        for (auto &cur : res) cout << cur << ' ';
        cout << '\n';
    }
    return 0;
}