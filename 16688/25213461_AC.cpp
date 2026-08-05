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
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;
const int mod = 998244353;

int dp[1010][1010];

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n,k; cin>>n>>k;
    int A[1010];
    vector<int> zip;
    for (int i=1; i<=n; i++) {
        cin>>A[i]; zip.pb(A[i]);
    }
    sort(ahen(zip));
    zip.erase(unique(ahen(zip)), zip.end());
    int sz = zmrl(zip);
    if (sz<k) {
        cout<<0<<'\n';
        return 0;
    }
    vector<int> Cnt(sz, 0);
    for (int i=1; i<=n; i++) {
        int idx = lower_bound(ahen(zip), A[i]) - zip.begin();
        ++Cnt[idx];
    }
    dp[0][0] = 1;
    dp[0][1] = Cnt[0];
    for (int i=1; i<sz; i++) {
        dp[i][0] = 1;
        for (int j=1; j<=min(i+1, k); j++) {
            dp[i][j] = (dp[i-1][j] + dp[i-1][j-1]*Cnt[i]%mod)%mod;
        }
    }
    cout<<dp[sz-1][k]<<'\n';
    return 0;
}