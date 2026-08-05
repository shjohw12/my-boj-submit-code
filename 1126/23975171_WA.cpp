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

int dp1[500500];
int dp2[500500];

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n; cin>>n;
    if (n==1) {
        cout<<-1<<'\n';
        return 0;
    }
    int A[55];
    for (int i=1; i<=n; i++) cin>>A[i];
    int sum=dp1[A[1]]=A[1];
    for (int i=2; i<=n/2; i++) {
        vector<pii> v;
        for (int j=0; j<=sum; j++) {
            if (j && !dp1[j]) continue;
            if (dp1[j+A[i]] < dp1[j]+A[i]) {
                v.pb({j+A[i], dp1[j]+A[i]});
            }
            if (dp1[abs(j-A[i])] < dp1[j]+A[i]) {
                v.pb({abs(j-A[i]), dp1[j]+A[i]});
            }
        }
        sum+=A[i];
        for (auto &cur : v) {
            dp1[cur.fi] = max(dp1[cur.fi], cur.se);
        }
    }
    sum=dp2[A[n/2+1]]=A[n/2+1];
    for (int i=n/2+2; i<=n; i++) {
        vector<pii> v;
        for (int j=0; j<=sum; j++) {
            if (j && !dp2[j]) continue;
            if (dp2[j+A[i]] < dp2[j]+A[i]) {
                v.pb({j+A[i], dp2[j]+A[i]});
            }
            if (dp2[abs(j-A[i])] < dp2[j]+A[i]) {
                v.pb({abs(j-A[i]), dp2[j]+A[i]});
            }
        }
        sum+=A[i];
        for (auto &cur : v) {
            dp2[cur.fi] = max(dp2[cur.fi], cur.se);
        }
    }
    int res=-1;
    for (int i=0; i<=500000; i++) {
        if (dp1[i]&&dp2[i]) {
            res=max(res, (dp1[i]+dp2[i])/2);
        }
    }
    cout<<res<<'\n';
    return 0;
}