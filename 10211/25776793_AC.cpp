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
    int TC; cin>>TC;
    int A[1010];
    int psum[1010];
    psum[0] = 0;
    for (int tc=1; tc<=TC; tc++) {
        int n; cin>>n;
        for (int i=1; i<=n; i++) cin>>A[i];
        for (int i=1; i<=n; i++) {
            psum[i] = psum[i-1] + A[i];
        }
        int mmin = psum[0];
        int res = minf;
        for (int i=1; i<=n; i++) {
            res = max(res, psum[i] - mmin);
            mmin = min(mmin, psum[i]=psum[i-1]+A[i]);
        }
        cout<<res<<'\n';
    }
    return 0;
}