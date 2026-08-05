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
using ll = __int128_t;

const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

int A[300300];
ll psum[300300];
ll psum2[300300];

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n; cin>>n;
    for (int i=1; i<=n; i++) cin>>A[i];
    for (int i=1; i<=n; i++) {
        psum[i] = psum[i-1] + A[i]*(i&1 ? 1 : -1);
        psum2[i] = psum2[i-1] + A[i]*i*(i&1 ? 1 : -1);
    }
    for (int i=1; i<=n; i++) {
        ll a = (psum2[n]-psum2[i-1]-(i-1)*(psum[n]-psum[i-1]))*(i&1 ? 1 : -1);
        a += ((n-i+1)*psum[i-1]+psum2[i-1])*((n-i)&1 ? 1 : -1);
        cout<<(int)(a)<<' ';
    }
    cout<<'\n';
    return 0;
}