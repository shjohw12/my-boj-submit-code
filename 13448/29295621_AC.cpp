#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
#define x first
#define y second
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

int dp[55][100100];

struct node {
    int M,P,R;
};

node A[100100];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n,T; cin>>n>>T;
    int res = 0;
    for (int i=1; i<=n; i++) cin>>A[i].M;
    for (int i=1; i<=n; i++) cin>>A[i].P;
    for (int i=1; i<=n; i++) cin>>A[i].R;

    sort(A+1, A+n+1, [](node &n1, node &n2) {
        return n1.P*n2.R > n1.R*n2.P;
    });

    for (int i=1; i<=n; i++) {
        for (int t=1; t<=T; t++) {
            if (t < A[i].R) dp[i][t] = dp[i-1][t];
            else {
                dp[i][t] = max(dp[i-1][t], dp[i-1][t-A[i].R] + A[i].M - t*A[i].P);
            }
            res = max(res, dp[i][t]);
        }
    }

    cout<<res<<'\n';

    return 0;
}