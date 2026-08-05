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
const int mod = 1e9+7;

int fct[100100], inv[100100];

int comb(int x, int y) {
    return x>=y&&y>=0 ? fct[x]*inv[x-y]%mod*inv[y]%mod : 0;
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n,k; cin>>n>>k;
    int A[100100];
    for (int i=1; i<=n; i++) cin>>A[i];
    sort(A+1, A+n+1);
    fct[0] = fct[1] = inv[0] = inv[1] = 1;
    for (int i=2; i<=n; i++) {
        fct[i] = fct[i-1]*i%mod;
        inv[i] = -mod/i*inv[mod%i]%mod;
    }
    for (int i=2; i<=n; i++) {
        inv[i] = inv[i-1]*((inv[i]+mod)%mod)%mod;
    }
    int res = 0;
    for (int i=n; i>=k; i--) {
        res=(res+comb(i-1, k-1)*A[i]%mod)%mod;
    }
    cout<<res<<'\n';
    return 0;
}