#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
#define pb push_back
#define x first
#define y second
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;
const int mod = 1e9+7;

int A[10010];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n; cin>>n;
    for (int i=1; i<=n; i++) cin>>A[i];

    if (A[1] > 0 || A[n] > 0) {
        cout<<0<<'\n';
        return 0;
    }

    vector<int> dp(10001, 0);
    dp[0] = 1;
    vector<int> dp_nxt(10001);

    for (int i=1; i<n; i++) {
        if (A[i+1] == -1) {
            for (int j=0; j<=10000; j++) {
                dp_nxt[j] = dp[j];
                if (j > 0) dp_nxt[j] += dp[j-1];
                if (j < 10000) dp_nxt[j] += dp[j+1];
                dp_nxt[j] %= mod;
            }
        }
        else {
            fill(all(dp_nxt), 0);
            dp_nxt[A[i+1]] = dp[A[i+1]];
            if (A[i+1] > 0) dp_nxt[A[i+1]] += dp[A[i+1]-1];
            if (A[i+1] < 10000) dp_nxt[A[i+1]] += dp[A[i+1]+1];
            dp_nxt[A[i+1]] %= mod;
        }
        swap(dp, dp_nxt);
    }
    cout<<dp[0]<<'\n';
    return 0;
}