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

int dp[1<<15][101];
int pw[55];
string str[15];
int R[15];

int gcd(int x, int y) {
    return y ? gcd(y, x%y) : x;
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n; cin>>n;
    for (int i=0; i<n; i++) cin>>str[i];
    int mod; cin>>mod;
    pw[0]=1;
    for (int i=1; i<=50; i++) pw[i]=pw[i-1]*10%mod;

    for (int i=0; i<n; i++) {
        for (int j=0; j<zmrl(str[i]); j++) {
            int a = str[i][j]-'0';
            R[i] = (R[i] + pw[zmrl(str[i])-1-j]*a%mod) % mod;
        }
    }
    dp[0][0]=1;
    for (int i=0; i<(1LL<<n); i++) {
        for (int j=0; j<n; j++) {
            if (i&(1LL<<j)) continue;
            for (int k=0; k<mod; k++) {
                int nxt = (k*pw[zmrl(str[j])]%mod + R[j])%mod;
                dp[i|(1LL<<j)][nxt] += dp[i][k];
            }
        }
    }
    int q=1;
    for (int i=1; i<=n; i++) q*=i;
    int p = dp[(1LL<<n)-1][0];
    if (!p) {
        cout<<"0/1"<<'\n';
        return 0;
    }
    int g = gcd(p,q);
    cout<< p/g << '/' << q/g << '\n';

    return 0;
}