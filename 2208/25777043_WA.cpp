#include<bits/stdc++.h>
#define int long long
#define zmrl(x) signed((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define mt make_tuple
#define fi first
#define se second
using namespace std;
using pi = pair<int,int>;

const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;



signed main() {
    ios_base::sync_with_stdio(0); cin.tie(0);
    int n,m; cin>>n>>m;
    int A[100100];
    for (int i=1; i<=n; i++) cin>>A[i];
    int psum[100100]; psum[0] = 0;
    for (int i=1; i<=n; i++) {
        psum[i] = psum[i-1] + A[i];
    }
    int pmin[100100]; pmin[0] = 0;
    int res = minf;
    for (int i=1; i<=n; i++) {
        if (i-m >= 0) res = max(res, psum[i]-pmin[i-m]);
        pmin[i] = min(pmin[i-1], psum[i]=psum[i-1]+A[i]);
    }
    cout<<res<<'\n';
    return 0;
}