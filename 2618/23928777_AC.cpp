#include<bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define fi first
#define se second
using namespace std;
using pii = pair<int,int>;
using pp = pair<int, bool>;

int dp[1010][1010];
int par[1010][1010];
bool dp2[1010][1010];

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n,w; cin>>n>>w;
    memset(dp, 0x40, sizeof(dp));
    pii A[1010];
    A[0]={1,1};
    A[1]={n,n};
    for (int i=2; i<=w+1; i++) cin>>A[i].fi>>A[i].se;
    dp[2][1] = A[2].fi+A[2].se-2;
    dp2[2][1] = 0;
    dp[2][0] = n*2-A[2].fi-A[2].se;
    dp2[2][0] = 1;

    for (int i=2; i<=w; i++) {
        for (int j=0; j<i; j++) {
            int a = dp[i][j]+abs(A[i+1].fi-A[i].fi)+abs(A[i+1].se-A[i].se);
            if (dp[i+1][j] > a) {
                dp[i+1][j] = a;
                dp2[i+1][j] = dp2[i][j];
                par[i+1][j] = j;
            }

            a = dp[i][j]+abs(A[i+1].fi-A[j].fi)+abs(A[i+1].se-A[j].se);
            if (dp[i+1][i] > a) {
                dp[i+1][i] = a;
                dp2[i+1][i] = !dp2[i][j];
                par[i+1][i] = j;
            }

        }
    }

    int res = 1LL<<29;
    int curi=w+1, curj;
    for (int j=0; j<=w; j++) {
        if (dp[w+1][j] < res) {
            res = dp[w+1][j];
            curj=j;
        }
    }
    vector<int> v;
    while (curi>=2) {
        v.pb(dp2[curi][curj]);
        curj = par[curi--][curj];
    }
    reverse(ahen(v));
    cout<<res<<'\n';
    for (auto &cur: v) cout<<cur+1<<'\n';

    return 0;
}