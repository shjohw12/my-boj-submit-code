#include<bits/stdc++.h>
#define int long long
#define double long double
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
    cout<<fixed<<setprecision(10);
    int n; cin>>n;
    map<int,pi> ma;
    ma[n-1] = pi(0,1);
    int res = 0;
    for (int i=1; i<=n; i++) {
        int a; cin>>a;
        auto it = ma.lower_bound(a);
        assert(it != ma.end());
        int ri = it->x;
        int le = (it->y).x;
        int lv = (it->y).y;
        res += lv;
        if (a != le) ma[a-1] = pi(le, lv+1);
        if (a != ri) ma[ri] = pi(a+1, lv+1);
    }
    cout<<res<<'\n';
    return 0;
}