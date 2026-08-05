#include<bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int TC; cin>>TC;
    for (int tc=1; tc<=TC; tc++) {
        int n,k; cin>>n>>k;
        int res = 1e18;
        for (int i=2; i*i<=k; i++) {
            while (k%i==0) k/=i;
            int ii=i;
            int tmp = 0;
            while (n/ii>0) {
                tmp += n/ii;
                ii*=i;
            }
            res = min(res, tmp);
        }
        if (k>1) {
            int ii=k;
            int tmp = 0;
            while (n/ii>0) {
                tmp += n/ii;
                ii*=k;
            }
            res = min(res, tmp);
        }
        cout << res << '\n';
    }
    return 0;
}