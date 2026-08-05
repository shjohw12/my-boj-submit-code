#include<bits/stdc++.h>
#define int long long
#define sz(x) (int)(x).size()
#define all(x) (x).begin(),(x).end()
#define pb push_back
#define x first
#define y second
using namespace std;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;



signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n,m; cin>>n>>m;
    vector<pi> v(n);
    for (auto &i : v) cin>>i.x>>i.y;
    sort(all(v));
    int res = 0;
    int prv = 0;
    for (auto &[p,num] : v) {
        if (num < prv) res += prv-num;
        prv = num;
    }
    cout<<res+prv<<'\n';
    return 0;
}