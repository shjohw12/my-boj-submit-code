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

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n; cin>>n;
    int A[55];
    A[0] = 0;
    for (int i=1; i<=n; i++) cin>>A[i];
    int dp[100100];
    dp[0] = 0; dp[1] = 1;
    for (int i=2; i<=100000; i++) {
        dp[i] = i;
        for (int j=1; j<=n&&A[j]<=i; j++) {
            dp[i] = min(dp[i], dp[i-A[j]]+1);
        }
    }
    int grd[100100];
    grd[0] = 0; grd[1] = 1;
    for (int i=2; i<=100000; i++) {
        int idx = upper_bound(A+1, A+n+1, i) - A - 1;
        grd[i] = grd[i-A[idx]]+1;
        if (grd[i] != dp[i]) {
            cout<<i<<'\n';
            return 0;
        }
    }
    cout<<-1<<'\n';
    return 0;
}