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

int n,m,k;
int dp[105][505];
int Cnt[105];

int f(int cnt, int x) {
    ++x;
    int q = (cnt+x-1)/x;
    if (cnt % x == 0) {
        return q*(q+1)/2*x;
    }
    return q*(q+1)/2*(x-1) + q*(q-1)/2;
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    cin>>n>>m>>k;
    for (int i=1; i<=n; i++) {
        int a; cin>>a;
        Cnt[a]++;
    }
    memset(dp, 0x3f, sizeof dp);
    memset(dp[0], 0, sizeof dp[0]);
    for (int i=1; i<=m; i++) {
        if (Cnt[i] == 0) {
            memcpy(dp[i], dp[i-1], sizeof dp[i]);
            continue;
        }
        for (int j=0; j<Cnt[i]; j++) {
            for (int it=j; it<=k; it++) {
                dp[i][it] = min(dp[i][it], dp[i-1][it-j] + f(Cnt[i], j));
            }
        }
    }
    int res = dp[m][0];
    for (int i=1; i<=k; i++) res = min(res, dp[m][i]);
    cout<<res<<'\n';
    return 0;
}