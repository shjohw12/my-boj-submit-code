#include<bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;
const int mod = 1e9+7;

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n; cin>>n;
    int fact[55], inv[55];
    fact[0] = fact[1] = inv[0] = inv[1] = 1;
    for (int i=2; i<55; i++) {
        fact[i] = fact[i-1]*i%mod;
        inv[i] = -mod/i*inv[mod%i]%mod;
    }
    for (int i=2; i<55; i++) {
        inv[i] = inv[i-1]*((inv[i]+mod)%mod)%mod;
    }
    int res = 0;
    for (int i=1; n-4*i >= 0 && 52-4*i >= n-4*i; i++) {
        int a = (fact[13]*inv[13-i]%mod*inv[i]%mod)*(fact[52-4*i]*inv[52-4*i-(n-4*i)]%mod*inv[n-4*i]%mod)%mod;
        if (i&1) res = (res+a)%mod;
        else res=(res-a+mod)%mod;
    }
    cout << res << '\n';
    return 0;
}