#include<bits/stdc++.h>
#define int long long
#define double long double
#define zmrl(x) signed((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define mt make_tuple
#define fi first
#define se second
using namespace std;
using pi = pair<int,int>;
using pp = pair<pi, pi>;

const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

int n;
pp A[50];

double f(double t) {
    double xmin = 1e18, xmax = -1e18;
    double ymin = xmin, ymax = xmax;
    for (int i=1; i<=n; i++) {
        double x = A[i].fi.fi + t*A[i].se.fi;
        double y = A[i].fi.se + t*A[i].se.se;
        xmin = min(xmin, x);
        xmax = max(xmax, x);
        ymin = min(ymin, y);
        ymax = max(ymax, y);
    }
    return max(xmax-xmin, ymax-ymin);
}

signed main() {
    ios_base::sync_with_stdio(0); cin.tie(0);
    cout<<fixed;
    cout.precision(10);
    cin>>n;
    for (int i=1; i<=n; i++) cin>>A[i].fi.fi>>A[i].fi.se>>A[i].se.fi>>A[i].se.se;
    double lo=0, hi=1e18;
    for (int it=0; it<100; it++) {
        double le=(lo*2+hi)/3, ri=(lo+hi*2)/3;
        if (f(le) <= f(ri)) hi=ri;
        else lo=le;
    }
    cout<<f(lo)<<'\n';
    return 0;
}