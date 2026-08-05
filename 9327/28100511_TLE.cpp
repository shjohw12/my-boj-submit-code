#include<bits/stdc++.h>
// #define int ll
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

int A[105];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int TC; cin>>TC;
    int n,E;
    for (int tc=1; tc<=TC; tc++) {
        cin>>n>>E;
        for (int i=1; i<=n; i++) {
            cin>>A[i];
            A[i]<<=1;
        }

        if (accumulate(A+1, A+n+1, 0LL) < E) {
            cout<<"FULL"<<'\n';
            continue;
        }

        vector<int> dp(400400*n, inf);
        vector<int> dp_nxt(400400*n, inf);
        dp[0] = dp_nxt[0] = 0;

        int sum = 0;

        for (int i=1; i<=n; i++) {
            sum += A[i];
            for (int j=1; j<=sum; j++) {
                if (j < A[i]) dp_nxt[j] = min(dp[j], A[i]);
                else dp_nxt[j] = min(dp[j], dp[j-A[i]] + A[i]);
            }
            swap(dp, dp_nxt);
        }
        cout<<dp[E]/2<<'\n';
    }
    return 0;
}