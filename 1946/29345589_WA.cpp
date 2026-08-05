#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
#define x first
#define y second
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;



signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int TC; cin>>TC;
    int n;
    for (int tc=1; tc<=TC; tc++) {
        cin>>n;
        vector<pi> v(n);
        for (auto &[x,y] : v) cin>>x>>y;
        sort(all(v));
        vector<int> dp;
        for (auto &[_,y] : v) {
            auto it = upper_bound(all(dp), y, greater<int>());
            if (it == dp.end()) dp.push_back(y);
            else *it = y;
        }
        cout<<sz(dp)<<'\n';
    }
    return 0;
}