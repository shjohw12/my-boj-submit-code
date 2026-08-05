#include<bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define fi first
#define se second
using namespace std;
using pii = pair<int,int>;

vector<short> dp[10001];
bitset<10001> flag;

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n,m; cin>>n>>m;
    while (m--) {
        int a; cin>>a;
        flag[a] = true;
    }
    for (int i=1; i<=n; i++) {
        dp[i].resize(i,n);
    }
    for (int j=1; j<n; j++) dp[n][j]=0;
    for (int i=n-1; i>=2; i--) {
        if (flag[i]) continue;
        for (int j=1; j<i&&i+j-1<=n; j++) {
            for (int k=max(1LL, j-1); k<=j+1&&i+k<=n; k++) {
                dp[i][j] = min(dp[i][j], short(dp[i+k][k]+1));
            }
        }
    }
    cout<<(dp[2][1]+1>=n?-1:dp[2][1]+1)<<'\n';
    return 0;
}