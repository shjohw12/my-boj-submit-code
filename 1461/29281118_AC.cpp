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

    int n,m; cin>>n>>m;
    vector<int> v[2];
    for (int i=1; i<=n; i++) {
        int a; cin>>a;
        if (a > 0) v[0].push_back(a);
        else v[1].push_back(-a);
    }

    sort(all(v[0]), greater<int>());
    sort(all(v[1]), greater<int>());

    int res = 0;

    int mx = 0;

    for (int tt=0; tt<2; tt++) {
        for (int i=0; i<sz(v[tt]); i+=m) {
            res += 2*v[tt][i];
            mx = max(mx, v[tt][i]);
        }
    }

    res -= mx;

    cout<<res<<'\n';

    return 0;
}