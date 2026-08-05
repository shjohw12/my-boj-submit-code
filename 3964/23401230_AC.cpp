#include<bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;
using ll = __int128_t;

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int TC; cin>>TC;
    for (int tc=1; tc<=TC; tc++) {
        int nn,kk; cin>>nn>>kk;
        ll n=nn, k=kk;
        ll res = 1e18;
        for (ll i=2; i*i<=k; i++) {
            if (k%i > 0) continue;
            ll cnt = 0;
            while (k%i==0) {
                k/=i;
                cnt++;
            }
            ll tmp = 0;
            ll ii=i;
            while (ii<=n) {
                tmp += n/ii;
                ii*=i;
            }
            res = min(res, tmp/cnt);
        }
        if (k>1) {
            ll ii=k;
            ll tmp = 0;
            while (ii<=n) {
                tmp += n/ii;
                ii*=k;
            }
            res = min(res, tmp);
        }
        cout << (int)(res) << '\n';
    }
    return 0;
}