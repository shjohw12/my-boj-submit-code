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

int psum[300300], rpsum[300300], pw[300300];

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n; cin>>n;
    int A[300300];
    for (int i=1; i<=n; i++) cin>>A[i];
    sort(A+1, A+n+1);
    pw[0] = 1;
    for (int i=1; i<=n; i++) pw[i]=(pw[i-1]<<1)%mod;
    psum[0] = rpsum[n+1] = 0;
    for (int i=1; i<=n; i++) psum[i] = psum[i-1] + A[i];
    for (int i=n; i>=1; i--) rpsum[i] = rpsum[i+1] + A[i];
    int res = 0;
    for (int i=1; i<n; i++) {
        res = (res+(rpsum[n-i+1]-psum[i]+mod)%mod*pw[i-1]%mod)%mod;
    }
    cout << res << '\n';
    return 0;
}