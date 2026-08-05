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
const int mod = 1e9+7;

int root[5050];
int fact[5050], inv[5050];
int dp[5050];

int Find(int x) {
    return root[x] == x ? x : root[x] = Find(root[x]);
}

int comb(int x, int y) {
    return x>=y&&y>=0 ? fact[x]*inv[x-y]%mod*inv[y]%mod : 0;
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n,m; cin>>n>>m;
    fact[0] = fact[1] = inv[0] = inv[1] = 1;
    for (int i=1; i<=n; i++) root[i] = i;
    for (int i=2; i<=n; i++) {
        fact[i] = fact[i-1]*i%mod;
        inv[i] = -mod/i*inv[mod%i]%mod;
    }
    for (int i=2; i<=n; i++) {
        inv[i] = inv[i-1]*((inv[i]+mod)%mod)%mod;
    }
    dp[0] = dp[1] = 1;
    for (int i=1; i<n; i++) {
        for (int j=0; j<=i; j++) {
            dp[i+1] = (dp[i+1] + comb(i,j)*dp[i-j]%mod)%mod;
        }
    }
    int cnt = n;
    while (m--) {
        int x,y; cin>>x>>y;
        int fx = Find(x), fy = Find(y);
        if (fx == fy) {
            cout<<dp[cnt]<<'\n';
            continue;
        }
        root[fx] = fy;
        cout<<dp[--cnt]<<'\n';
    }
    return 0;
}