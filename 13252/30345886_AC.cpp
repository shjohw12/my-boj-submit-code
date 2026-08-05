#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

int m;
map<pi,double> dp;

double getres(int n, int k) {
    if (n == 0) return 1.;
    if (k == 0) return 0.;

    auto it = dp.find(pi(n,k));
    if (it != dp.end()) return it->second;

    int x = n/m, r = n%m;

    return dp[pi(n,k)] = (m-r)/double(m) * getres(n-x, k-1) + r/double(m) * getres(n-x-1, k-1);
}


signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    cout<<fixed<<setprecision(10);

    int n,k; cin>>n>>m>>k;

    cout<<1.-getres(n,k)<<'\n';

    return 0;
}