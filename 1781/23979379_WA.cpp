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
    int n; cin>>n;
    pii A[200200];
    for (int i=1; i<=n; i++) cin>>A[i].se>>A[i].fi;
    sort(A+1, A+n+1, greater<pii>());
    int res=0, lim=1;
    for (int i=1; i<=n; i++) {
        if (A[i].se >= lim) {
            res+=A[i].fi;
            lim++;
        }
    }
    cout<<res<<'\n';
    return 0;
}