#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;



signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n; cin>>n;
    vector<int> v(n);
    for (auto &i : v) cin>>i;

    int mx = *max_element(all(v));

    int mn = mx;

    int res = 0;

    for (int i=0; i<n; i++) {
        if (v[i] == mx) {
            res += mx - mn;
            mn = mx;
        }
        else mn = min(mn, v[i]);
    }

    res += mx - mn;

    cout<<res<<'\n';

    return 0;
}