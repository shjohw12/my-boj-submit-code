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

int f(int cnt, int t) {
    ++t;
    int q = (cnt+t-1)/t;
    if (cnt % t == 0) {
        return q*(q+1)/2*t;
    }
    int x = cnt - t*(q-1);
    int y = t - x;
    assert(x > 0 && y > 0);
    return q*(q+1)/2*x + q*(q-1)/2*y;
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