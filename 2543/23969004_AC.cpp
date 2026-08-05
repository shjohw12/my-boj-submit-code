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
const int mod = 20070713;

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n; cin>>n;
    pii A[100100];
    int dp[100100];
    for (int i=1; i<=n; i++) cin>>A[i].se>>A[i].fi;
    sort(A+1, A+n+1);
    dp[0]=1; dp[1]=2;
    for (int i=2; i<=n; i++) {
        int idx = lower_bound(A+1, A+i, mp(A[i].se, 0LL)) - A;
        dp[i]=(dp[i-1]+dp[idx-1])%mod;
    }
    cout<<dp[n]<<'\n';
    return 0;
}