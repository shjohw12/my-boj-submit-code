#include<bits/stdc++.h>
using namespace std;
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

using pd = pair<double,double>;

double getdist(pd a, pd b) {
    a.first -= b.first;
    a.second -= b.second;
    return sqrt(a.first * a.first + a.second * a.second);
}


signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    cout<<fixed<<setprecision(10);


    while (1) {
        int n; cin>>n;
        if (n == 0) break;
        vector<pd> A(n);
        for (auto &[i,j] : A) cin>>i>>j;

        double lo = -2e5, hi = 2e5;
        for (int tt=100; tt; tt--) {
            double le = (lo + lo + hi) / 3;
            double ri = (lo + hi + hi) / 3;
            double fle = 0, fri = 0;
            for (auto i : A) {
                fle = max(fle, getdist(pd(le,0), i));
                fri = max(fri, getdist(pd(ri,0), i));
            }
            if (fle > fri) lo = le;
            else hi = ri;
        }

        double mx = 0;

        for (auto i : A){
            mx = max(mx, getdist(pd(lo,0), i));
        }

        cout<<lo<<' '<<mx<<'\n';
    }


    return 0;
}