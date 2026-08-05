#include<bits/stdc++.h>
#define int long long
#define zmrl(x) signed((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define mt make_tuple
#define fi first
#define se second
using namespace std;
using pi = pair<int,int>;

const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;
const int mod = 1e9+7;
const int N = 4e6+5;

int fct[N], inv[N];

int comb(int x, int y) {
    return x>=y&&y>=0 ? fct[x]*inv[x-y]%mod*inv[y]%mod : 0;
}

signed main() {
    ios_base::sync_with_stdio(0); cin.tie(0);
    int n,k; cin>>n>>k;
    fct[0] = fct[1] = inv[0] = inv[1] = 1;
    for (int i=2; i<=n; i++) {
        fct[i] = fct[i-1]*i%mod;
        inv[i] = -mod/i*inv[mod%i]%mod+mod;
        if (inv[i] == mod) inv[i] = 0;
    }
    for (int i=2; i<=n; i++) {
        inv[i] *= inv[i-1];
        inv[i] %= mod;
    }
    cout<<comb(n,k)<<'\n';
    return 0;
}