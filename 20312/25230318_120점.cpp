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

int pw(int x, int y) {
    if (y==1) return x;
    int p = pw(x, y>>1);
    if (y&1) return p*p%mod*x%mod;
    return p*p%mod;
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n; cin>>n;
    int res = 0;
    int inv = 1;
    int pmul = 1;
    for (int i=1; i<n; i++) {
        int a; cin>>a;
        pmul = pmul*a%mod;
        res = (res+inv*pmul%mod)%mod;
        inv = (inv+pw(pmul, mod-2))%mod;
    }
    cout<<res<<'\n';
    return 0;
}