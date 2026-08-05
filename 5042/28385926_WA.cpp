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

int A[2020];
double dp[2020][2020];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    cout<<fixed<<setprecision(10);
    int n,L,W; cin>>n>>L>>W;
    for (int i=1; i<=n; i++) cin>>A[i];
    sort(A+1, A+n+1);
    double step = L / double(n/2 - 1);

    dp[1][0] = A[1];
    dp[0][1] = sqrt(W*W + A[1]*A[1]);

    for (int i=1; i<=n/2; i++) {
        for (int j=1; j<=n/2; j++) {
            // 위쪽에 놓을 때
            // step * (i-1)
            dp[i][j] = dp[i-1][j] + abs(step*(i-1) - A[i+j]);
            // 아래쪽에 놓을 때
            double d = abs(step*(j-1) - A[i+j]);
            dp[i][j] = min(dp[i][j], dp[i][j-1] + sqrt(W*W + d*d));
        }
    }

    cout<<dp[n/2][n/2]<<'\n';

    return 0;
}