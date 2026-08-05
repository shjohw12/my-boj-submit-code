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
    int ssum[25];
    int pw6[25];
    pw6[0]=1;
    for (int i=1; i<=20; i++) pw6[i]=pw6[i-1]*6;
    for (int tc=1; tc<=TC; tc++) {
        int n,k; cin>>n>>k;
        int sum = 0;
        for (int i=1; i<=n; i++) {
            cin>>A[i].fi;
            sum += A[i].fi;
            A[i].se = i;
        }
        if (sum >= k) {
            cout<<pw6[n]<<'\n';
            for (int i=1; i<=n; i++) cout<<0<<' ';
            cout<<'\n';
            continue;
        }
        sort(A+1, A+n+1);
        ssum[n+1] = 0;
        for (int i=n; i>=1; i--) {
            ssum[i] = ssum[i+1] + A[i].fi;
        }
        for (int i=1; i<=n; i++) {
            memset(dp[i], 0, sizeof(int)*(6*i+5));
            for (int j=1; j<=6; j++) {
                for (int it=i-1; it<=(i-1)*6; it++) {
                    dp[i][it+j] += dp[i-1][it];
                }
            }
        }
        int res = 0, rescnt;
        for (int i=1; i<=n; i++) {
            int x = 0;
            for (int j=k-ssum[i+1]; j<=6*i; j++) {
                x += dp[i][j];
            }
            int cur = x*pw6[n-i];
            if (cur > res) {
                res = cur;
                rescnt = i;
            }
        }
        vector<bool> flag(n+5, false);
        for (int i=1; i<=rescnt; i++) {
            flag[A[i].se] = true;
        }
        cout<<res<<'\n';
        for (int i=1; i<=n; i++) {
            cout<<flag[i]<<' ';
        }
        cout<<'\n';
    }
    return 0;
}