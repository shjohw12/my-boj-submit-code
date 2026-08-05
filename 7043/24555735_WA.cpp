#include<bits/stdc++.h>
#define int long long
#define zmrl(x) signed((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define fi first
#define se second
using namespace std;
using pii = pair<int,int>;

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n,t; cin>>n>>t;
    pii A[25025];
    for (int i=1; i<=n; i++) {
        cin>>A[i].fi>>A[i].se;
    }
    sort(A+1, A+n+1, [](pii &p, pii &q) {
        return p.fi != q.fi ? p.fi < q.fi : p.se > q.se;
    });
    A[n+1].fi = t+1;
    int prv = 0, cur = 0, res = 0;
    for (int i=1; i<=n+1&&res>=0; i++) {
        if (A[i].fi > prv) {
            if (A[i].fi > cur+1) {
                res=-1;
            }
            else {
                res++;
                cur = max(cur, A[i].se);
                if (cur == t) break;
                prv = cur;
            }
        }
        else cur = max(cur, A[i].se);
    }
    cout<<res<<'\n';
    return 0;
}