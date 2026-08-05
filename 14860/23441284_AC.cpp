#include<bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;
const int N = 15e6, mod = 1e9+7;

int mindiv[N+5];
int dp[N+5];

int pw(int a, int n) {
    if (n==1) return a;
    int t=pw(a, n/2);
    if (n&1) return t*t%mod*a%mod;
    return t*t%mod;
}


signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n,m; cin>>n>>m;
    if (n>m) swap(n,m);
    for (int i=2; i<=n; i+=2) mindiv[i] = 2;
    for (int i=3; i<=n; i+=2) {
        if (mindiv[i]) continue;
        mindiv[i] = i;
        for (int j=i*i; j<=n; j+=i*2) mindiv[j] = i;
    }
    int res = dp[1] = 1;
    for (int i=2; i<=n; i++) {
        int cur = i;
        int curres = 1;
        while (cur>1) {
            int tmp = 1;
            int d = mindiv[cur];
            while (cur%d==0) {
                cur/=d;
                tmp*=d;
            }
            if (tmp == i) {
                curres=dp[i/d]%mod*pw(d, m/i)%mod;
            }
            else {
                curres=curres*dp[tmp]%mod;
            }
        }
        dp[i] = curres;
        res=res*curres%mod;
    }
    cout << res << '\n';
    return 0;
}