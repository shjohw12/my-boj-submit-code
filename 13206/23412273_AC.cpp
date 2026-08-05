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
    int TC; cin>>TC;
    for (int tc=1; tc<=TC; tc++) {
        int n; cin>>n;
        int A[1000100];
        for (int i=1; i<=n; i++) cin>>A[i];
        vector<int> div(1010, 1);
        for (int i=1; i<=n; i++) {
            for (int j=2; j*j<=A[i]; j++) {
                if (A[i]%j) continue;
                int tmp = 1;
                while (A[i]%j == 0) {
                    A[i]/=j;
                    tmp*=j;
                }
                div[j] = max(div[j], tmp);
            }
            if (A[i]>1) {
                div[A[i]] = max(div[A[i]], A[i]);
            }
        }
        int res = 1;
        for (int i=2; i<1000; i++) {
            res = (res*div[i])%mod;
        }
        cout << res << '\n';
    }
    return 0;
}