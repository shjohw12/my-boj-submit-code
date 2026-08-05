#include<bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define fi first
#define se second
using namespace std;
using pii = pair<int,int>;
const int inf = 1e8;

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int TC; cin>>TC;
    for (int tc=1; tc<=TC; tc++) {
        int n,k; cin>>n>>k;
        pii A[10010];
        int mmax = -inf, mmin = inf;
        for (int i=1; i<=n; i++) {
            cin>>A[i].fi>>A[i].se;
            mmax = max(mmax, A[i].se);
            mmin = min(mmin, A[i].se);
        }
        sort(A+1, A+n+1);
        int le=0, ri=mmax-mmin, res;
        while (le<=ri) {
            int mid = le+ri>>1;
            int cnt = 1;
            int lo = A[1].se, hi = A[1].se;
            for (int i=2; i<=n&&cnt<=k; i++) {
                lo = min(lo, A[i].se);
                hi = max(hi, A[i].se);
                if (hi-lo > mid) {
                    cnt++;
                    lo = hi = A[i].se;
                }
            }
            if (cnt<=k) {
                ri=mid-1;
                res=mid;
            }
            else le=mid+1;
        }
        cout<<res/2;
        if (res&1) cout<<".5\n";
        else cout<<".0\n";
    }
    return 0;
}