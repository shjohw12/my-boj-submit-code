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

    int n; cin>>n;
    vector<pi> v(n);
    for (auto &[s,t] : v) cin>>t>>s;
    sort(all(v));
    int res = inf;
    for (int i=0; i<n; i++) {
        if (i > 0) v[i].y += v[i-1].y;
        res = min(res, v[i].x - v[i].y);
    }

    if (res < 0) res = -1;
    cout<<res<<'\n';



    return 0;
}