#include<bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n; cin>>n;
    int A[10010];
    for (int i=1; i<n; i++) cin>>A[i];
    int dp[10010];
    dp[1] = 0;
    for (int i=2; i<=n; i++) {
        int tmp[10010];
        tmp[1] = A[i-1];
        tmp[i] = 0;
        for (int j=2; j<i; j++) {
            tmp[j] = min(dp[j-1], A[i-1]+dp[i-j]);
        }
        memcpy(dp+1, tmp+1, sizeof(int)*i);
    }
    cout << dp[n/2] << '\n';
    return 0;
}