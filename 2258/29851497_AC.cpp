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

    int n,m; cin>>n>>m;
    vector<pi> v(n);
    for (auto &[i,j] : v) {
        cin>>j>>i;
        j = -j;
    }
    sort(all(v));
    int sum = 0;
    int con;
    int res = inf;

    for (int i=0; i<n; i++) {
        v[i].second *= -1;
        sum += v[i].second;
        if (i > 0 && v[i].first == v[i-1].first) {
            con++;
        }
        else con = 1;
        if (sum >= m) {
            res = min(res, v[i].first * con);
        }
    }

    if (res == inf) res = -1;

    cout<<res<<'\n';

    return 0;
}