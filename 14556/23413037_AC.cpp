#include<bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;
const int mod = 1e9+9;

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n; cin>>n;
    int f[50050]; f[1] = 1;
    for (int i=2; i<=n; i++) {
        f[i]=(2*i-1)*f[i-1]%mod;
    }
    cout << f[n] << '\n';
    return 0;
}