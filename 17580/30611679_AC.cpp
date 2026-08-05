#include<bits/stdc++.h>
using namespace std;
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;





signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    while (1) {
        int n,m; cin>>n>>m;
        if (n == 0) break;

        vector<int> A(n+5), B(n+5), D(n+5);
        for (int i=1; i<=n; i++) cin>>A[i];
        for (int i=1; i<=n; i++) cin>>B[i];

        for (int i=1; i<=n; i++) {
            D[i] = B[i] - A[i];
            if (D[i] < 0) D[i] += m;
        }

        vector<int> dp(n+5, inf);
        dp[0] = D[1];

        for (int i=2; i<=n; i++) {
            vector<int> dp_nxt(n+5, inf);
            for (int j=0; j<=n; j++) {
                for (int k=max(j-2, 0LL); k<=min(n, j+2); k++) {
                    if (j*m + D[i] <= k*m + D[i-1]) {
                        dp_nxt[j] = min(dp_nxt[j], dp[k]);
                    }
                    else {
                        dp_nxt[j] = min(dp_nxt[j], dp[k] + j*m + D[i] - (k*m + D[i-1]));
                    }
                }
            }
            swap(dp,dp_nxt);
        }

        cout<<*min_element(all(dp))<<'\n';
    }

    return 0;
}