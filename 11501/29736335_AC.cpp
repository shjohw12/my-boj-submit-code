#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

int A[1001001];
int smax[1001001];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int TC; cin>>TC;
    int n;
    for (int tc=1; tc<=TC; tc++) {
        cin>>n;
        for (int i=1; i<=n; i++) cin>>A[i];
        smax[n+1] = 0;
        for (int i=n; i; i--) {
            smax[i] = max(smax[i+1], A[i]);
        }
        int res = 0, cnt = 0;
        for (int i=1; i<=n; i++) {
            if (smax[i+1] > A[i]) {
                res -= A[i];
                ++cnt;
            }
            else {
                res += cnt * A[i];
                cnt = 0;
            }
        }
        cout<<res<<'\n';
    }
    return 0;
}