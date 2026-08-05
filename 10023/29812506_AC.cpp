#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

int A[105];
int dp[100100];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n,B; cin>>n>>B;
    vector<int> v(B);
    for (auto &i : v) cin>>i;

    for (int i=1; i<=n; i++) cin>>A[i];

    memset(dp, 0x3f, sizeof(dp));
    dp[0] = 0;
    for (int i=1; i<=100000; i++) {
        for (auto j : v) {
            if (i - j >= 0) {
                dp[i] = min(dp[i], dp[i-j] + 1);
            }
        }
    }

    int res = 0;

    for (int i=1; i<=n; i++) {
        int dif = A[i] - (A[i-1] ? A[i-1] - 1 : 0);
        if (dp[dif] == inf) {
            cout<<-1<<'\n';
            return 0;
        }
        res += dp[dif];
    }

    cout<<res<<'\n';

    return 0;
}