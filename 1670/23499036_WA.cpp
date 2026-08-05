#include<bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;
const int mod = 987654321;

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n; cin>>n;
    int dp[10010];
    dp[0] = dp[2] = 1;
    for (int i=4; i<=n; i+=2) {
        int &ref = dp[i];
        ref = 0;
        for (int j=2; i-j>=j; j+=2) {
            ref = (ref+2*dp[i-j]%mod)%mod;
        }
    }
    cout << dp[n] << '\n';
    return 0;
}