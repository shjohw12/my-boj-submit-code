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

int dp[1010][1010];

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n; cin>>n;
    int A[1010], invB[1010];
    vector<int> adj[1010];
    for (int i=1; i<=n; i++) cin>>A[i];
    for (int i=1; i<=n; i++) {
        int a; cin>>a;
        invB[a] = i;
    }
    for (int i=1; i<=n; i++) {
        for (int j=max(1LL, A[i]-4); j<=min(n, A[i]+4); j++) {
            adj[i].pb(invB[j]);
        }
    }
    for (int i=n; i>=1; i--) {
        sort(ahen(adj[i]));
        for (int j=1; j<=n; j++) {
            dp[i][j] = dp[i+1][j];
            int idx = lower_bound(ahen(adj[i]), j) - adj[i].begin();
            if (idx < zmrl(adj[i])) {
                dp[i][j] = max(dp[i][j], dp[i+1][adj[i][idx]+1]+1);
            }
        }
    }
    cout<<dp[1][1]<<'\n';
    return 0;
}