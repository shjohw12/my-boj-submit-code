#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
#define pb push_back
#define x first
#define y second
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

int A[1010][1010];
int dp[1010][1010];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int h,w,n; cin>>h>>w>>n;

    for (int i=1; i<=h; i++) {
        for (int j=1; j<=w; j++) {
            cin>>A[i][j];
        }
    }

    dp[1][1] = n-1;
    for (int i=1; i<=h; i++) {
        for (int j=1; j<=w; j++) {
            dp[i][j+1] += dp[i][j]/2;
            dp[i+1][j] += dp[i][j]/2;
            if (dp[i][j]&1) {
                if (A[i][j]) dp[i][j+1]++;
                else dp[i+1][j]++;
            }
        }
    }

    int i,j;

    for (i=1,j=1; i<=h && j<=w;) {
        if (dp[i][j]&1) A[i][j]^=1;
        if (A[i][j]) j++;
        else i++;
    }


    cout<<i<<' '<<j<<'\n';




    return 0;
}