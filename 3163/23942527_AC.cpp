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

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int TC; cin>>TC;
    pii A[100100];
    for (int tc=1; tc<=TC; tc++) {
        int n,L,k; cin>>n>>L>>k;
        vector<int> lv,rv;
        for (int i=0; i<n; i++) {
            cin>>A[i].fi>>A[i].se;
            if (A[i].se>0) rv.pb(L-A[i].fi);
            else lv.pb(A[i].fi);
        }
        sort(ahen(lv));
        sort(ahen(rv));
        int lp=0, rp=n-1,cnt=k;
        int res;
        for (int li=0,ri=0;cnt;cnt--) {
            // printf("lp%lld rp%lld lv%lld rv%lld\n", lp, rp, lv[li], rv[ri]);
            if (li==zmrl(lv)) {
                res=A[rp--].se;
                ri++;
                continue;
            }
            if (ri==zmrl(rv)) {
                res=A[lp++].se;
                li++;
                continue;
            }
            if (lv[li]<rv[ri]) {
                res=A[lp++].se;
                li++;
            }
            else if (lv[li]>rv[ri]) {
                res=A[rp--].se;
                ri++;
            }
            else {
                if (A[lp].se < A[rp].se) {
                    res=A[lp++].se;
                    li++;
                }
                else {
                    res=A[rp--].se;
                    ri++;
                }
            }
        }
        cout<<res<<'\n';
    }
    return 0;
}