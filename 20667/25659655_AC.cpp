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
using ti = tuple<int,int,int>;

const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

int dp[1010][505];

signed main() {
    ios_base::sync_with_stdio(0); cin.tie(0);
    int n, cpu_target, mem_target; cin>>n>>cpu_target>>mem_target;
    ti A[105];
    for (int i=1; i<=n; i++) {
        int a,b,c; cin>>a>>b>>c;
        A[i] = mt(a,b,c);
    }
    memset(dp, -1, sizeof(dp));
    dp[0][0] = 0;
    for (int i=1; i<=n; i++) {
        auto &[cpu, mem, pri] = A[i];
        for (int j=cpu_target; j>=0; j--) {
            for (int k=(i-1)*5; k>=0; k--) {
                if (dp[j][k] == -1) continue;
                int jj = min(cpu_target, cpu+j);
                int kk = k+pri;
                dp[jj][kk] = max(dp[jj][kk], dp[j][k]+mem);
            }
        }
    }
    int res = -1;
    for (int i=1; i<=5*n; i++) {
        if (dp[cpu_target][i] >= mem_target) {
            res = i;
            break;
        }
    }
    cout<<res<<'\n';
    return 0;
}