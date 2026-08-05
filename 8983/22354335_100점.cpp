#include <bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n,m,dist; cin>>n>>m>>dist;
    vector<int> xidx;
    for (int i=1; i<=n; i++) {
        int a; cin>>a;
        xidx.pb(a);
    }
    sort(xidx.begin(), xidx.end());
    int res = 0;
    while (m--) {
        int a,b; cin>>a>>b;
        if (b > dist) continue;
        int x = dist-b;
        int idx = lower_bound(xidx.begin(), xidx.end(), a-x) - xidx.begin();
        if (idx != zmrl(xidx) && xidx[idx] <= a+x) res++;
    }
    cout << res << '\n';
    return 0;
}