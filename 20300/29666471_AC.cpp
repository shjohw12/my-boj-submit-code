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
    vector<int> v(n); for (auto &i : v) cin>>i;
    sort(all(v));
    int res = 0;
    if (n & 1) res = v.back();
    for (int i=0, j=n-1-(n&1); i<j; i++, j--) {
        res = max(res, v[i] + v[j]);
    }
    cout<<res<<'\n';


    return 0;
}