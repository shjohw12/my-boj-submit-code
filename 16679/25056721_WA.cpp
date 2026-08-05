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

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int TC; cin>>TC;
    pii A[25];
    int dp[25][125];
    dp[0][0] = 1;
    for (int tc=1; tc<=TC; tc++) {
        int n,k; cin>>n>>k;
        int sum = 0;
        for (int i=1; i<=n; i++) {
            cin>>A[i].fi;
            sum += A[i].fi;
            A[i].se = i;
        }
        if (sum >= k) {
            int p = 1;
            for (int i=1; i<=n; i++) p*=6;
            cout<<p<<'\n';
            for (int i=1; i<=n; i++) cout<<0<<' ';
            cout<<'\n';
            continue;
        }
        sort(A+1, A+n+1);
        int idx;
        for (idx=1; idx<=n&&A[idx].fi<=3; idx++) {
            sum -= A[idx].fi;
            sum += 6;
        }
        for (;sum<k; idx++) {
            sum -= A[idx].fi;
            sum += 6;
        }
        sum = 0;
        for (int j=idx; j<=n; j++) {
            sum += A[j].fi;
        }
        assert(6*(idx-1) + sum >= k);
        --idx;
        k -= sum;
        for (int i=1; i<=idx; i++) {
            memset(dp[i], 0, sizeof(int)*(6*i+5));
            for (int j=1; j<=6; j++) {
                for (int it=i-1; it<=(i-1)*6; it++) {
                    dp[i][it+j] += dp[i-1][it];
                }
            }
        }
        int res = 0;
        for (int i=k; i<=idx*6; i++) res += dp[idx][i];
        for (int i=1; i<=n-idx; i++) res *= 6;
        cout<<res<<'\n';
        vector<bool> flag(n+5, false);
        for (int i=1; i<=idx; i++) {
            flag[A[i].se] = true;
        }
        for (int i=1; i<=n; i++) {
            cout<<flag[i]<<' ';
        }
        cout<<'\n';
    }
    return 0;
}