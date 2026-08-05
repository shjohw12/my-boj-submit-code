#include<bits/stdc++.h>
#define int long long
#define sz(x) (int)(x).size()
#define all(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define mt make_tuple
#define x first
#define y second
using namespace std;
using pi = pair<int,int>;

const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;



signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    int n,k,mod; cin>>n>>k>>mod;
    int fct[2020], inv[2020];
    fct[0] = fct[1] = inv[0] = inv[1] = 1;
    for (int i=2; i<=mod; i++) {
        fct[i] = fct[i-1]*i%mod;
        inv[i] = -mod/i*inv[mod%i]%mod+mod;
        if (inv[i]==mod) inv[i]=0;
    }
    for (int i=2; i<=mod; i++) {
        inv[i] = inv[i]*inv[i-1]%mod;
    }
    auto comb = [&](int x, int y) {
        return x>=y&&y>=0 ? fct[x]*inv[x-y]%mod*inv[y]%mod : 0;
    };
    int res = 1;
    while ( k) {
        res=res*comb(n%mod, k%mod)%mod;
        n/=mod; k/=mod;
    }
    cout<<res<<'\n';
    return 0;
}