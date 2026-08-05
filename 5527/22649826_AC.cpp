#include <bits/stdc++.h>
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
    int A[100100], dp[100100], rdp[100100];
    for (int i=1; i<=n; i++) cin>>A[i];
    int res = rdp[1] = dp[n] = 1;
    vector<int> v;
    for (int i=n-1; i>=1; i--) {
        if (A[i]^A[i+1]) dp[i] = dp[i+1] + 1;
        else {
            v.pb(i);
            dp[i] = 1;
        }
        res = max(res, dp[i]);
    }
    for (int i=2; i<=n; i++) {
        if (A[i]^A[i-1]) rdp[i] = rdp[i-1] + 1;
        else rdp[i] = 1;
    }
    reverse(ahen(v));
    A[0] = -1;
    for (int i=1; i<=n; i++) {
        auto it = lower_bound(ahen(v), i);
        if (it != v.end()) {
            res = max(res, dp[i]+dp[*it+1]+(A[i] == A[i-1] ? rdp[i-1] : 0));
        }
    }
    cout << res << '\n';
    return 0;
}