#include <bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n; cin>>n;
    cout << 0 << '\n';
    int cnt = 0, a; cin>>a;
    map<pii, int> m;
    if (a-1 >= 1) m[{1, a-1}] = 1;
    if (n >= a+1) m[{a+1, n}] = 1;
    for (int i=1; i<n; i++) {
        cin>>a;
        auto it = prev(m.lower_bound({a, n+1}));
        cout << (cnt += it->se) << '\n';
        if (it->fi.fi != it->fi.se) {
            if (a-1 >= it->fi.fi) m[{it->fi.fi, a-1}] = it->se+1;
            if (it->fi.se >= a+1) m[{a+1, it->fi.se}] = it->se+1;
        }
        m.erase(it);
    }
    return 0;
}