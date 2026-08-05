#include<bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;
const int mod = 1e9+7;


signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n,k; cin>>n>>k;

    int dp[100100];

    for (int i=1; i<=k; i++) dp[i] = 1;

    for (int i=2; i<=n; i++) {
        int sum = 0;
        for (int j=1; j<=k; j++) sum = (sum+dp[j])%mod;
        int tmp[100100];
        for (int j=1; j<=k; j++) tmp[j] = sum;
        for (int j=1; j<=k; j++) {
            for (int l=j*2; l<=k; l+=j) {
                tmp[l] = (tmp[l]-dp[j]+mod)%mod;
            }
        }
        memcpy(dp+1, tmp+1, sizeof(int)*k);
    }

    int res = 0;
    for (int i=1; i<=k; i++) res = (res+dp[i])%mod;

    cout << res << '\n';


    return 0;
}