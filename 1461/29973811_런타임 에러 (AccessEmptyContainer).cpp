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
    vector<int> v,u;
    for (int i=0; i<n; i++) {
        int a; cin>>a;
        if (a > 0) v.push_back(a);
        else u.push_back(-a);
    }
    sort(all(v), greater<int>());
    sort(all(u), greater<int>());

    int res = 0;

    for (int i=0; i<sz(v); i+=m) {
        res += v[i] * 2;
    }

    for (int i=0; i<sz(u); i+=m) {
        res += u[i] * 2;
    }

    if (sz(u) == 0) res -= u.front();
    else if (sz(v) == 0) res -= v.front();
    else res -= max(v.front(), u.front());
    
    cout<<res<<'\n';

    return 0;
}