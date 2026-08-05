#include<bits/stdc++.h>
#define zmrl(x) signed((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define fi first
#define se second
using namespace std;
using pii = pair<int,int>;
const int inf = 0x3f3f3f3f;
const int minf = 0xc0c0c0c0;

int dp[3030][3030];

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int a,b,c; cin>>a>>b>>c;
    char A[3030], B[3030]; cin>>(A+1)>>(B+1);
    int n = strlen(A+1), m = strlen(B+1);
    for (int i=1; i<=n; i++) {
        for (int j=1; j<=m; j++) {
            if (A[i]==B[j]) {
                dp[i][j] = dp[i-1][j-1]+1;
            }
            else {
                dp[i][j] = max(dp[i-1][j], dp[i][j-1]);
            }
        }
    }
    string lcs;
    for (int i=n,j=m; i>=1&&j>=1; ) {
        if (A[i]==B[j] && dp[i-1][j-1]+1 == dp[i][j]) {
            lcs.pb(A[i]);
            i--; j--;
        }
        else {
            if (dp[i-1][j] > dp[i][j-1]) {
                i--;
            }
            else {
                j--;
            }
        }
    }
    reverse(ahen(lcs));
    int aprv=0, bprv=0;
    int res = zmrl(lcs)*a;
    for (auto &cur : lcs) {
        int acur=aprv, bcur=bprv;
        int x,y;
        while (1) {
            ++acur;
            if (A[acur] == cur) {
                x = acur-aprv-1;
                aprv = acur;
                break;
            }
        }
        while (1) {
            ++bcur;
            if (B[bcur] == cur) {
                y = bcur-bprv-1;
                bprv = bcur;
                break;
            }
        }
        res += max((x+y)*b, min(x,y)*c + (x+y-2*min(x,y))*b);
    }
    int x = n-aprv, y = m-bprv;
    res += max((x+y)*b, min(x,y)*c + (x+y-2*min(x,y))*b);
    cout<<res<<'\n';
    return 0;
}