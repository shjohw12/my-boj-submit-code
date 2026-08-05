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

int A[5050];
short dp[5050][5050];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n; cin>>n;
    for (int i=1; i<=n; i++) cin>>A[i];
    sort(A+1, A+n+1);
    short res = dp[n-1][n] = 2;
    for (int i=n-2; i; i--) {
        for (int j=i+1; j<=n; j++) {
            int d = A[j] - A[i];
            int idx = lower_bound(A+j+1, A+n+1, A[j]+d) - A;
            if (idx != n+1 && A[idx] == A[j]+d) {
                res = max(res, dp[i][j] = dp[j][idx] + 1);
            }
            else dp[i][j] = 2;
        }
    }

    cout<<res<<'\n';
    return 0;
}