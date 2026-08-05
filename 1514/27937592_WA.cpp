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

char A[105];
char B[105];
int dp[105][1010];

int bit(int a1, int a2, int a3) {
    a1+=10;
    a1%=10;
    a2+=10;
    a2%=10;
    a3+=10;
    a3%=10;
    return a1*1 + a2*10 + a3*100;
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n; cin>>n>>(A+1)>>(B+1);
    memset(dp, 0x3f, sizeof dp);
    memset(dp[n+1], 0, sizeof dp[n+1]);
    A[n+1] = A[n+2] = A[n+3] = B[n+1] = B[n+2] = B[n+3] = '0';
    for (int i=n; i; i--) {
        for (int j=0; j<1000; j++) {
            int jj = j;
            int a1 = jj%10;
            jj/=10;
            int a2 = jj%10;
            jj/=10;
            int a3 = jj%10;
            // +
            int k = ((B[i]-'0')-a1+10)%10;
            if (k == 0) {
                dp[i][j] = min(dp[i][j], dp[i+1][bit(a2, a3, A[i+3]-'0')]);
            }
            else if (k <= 3) {
                dp[i][j] = min(dp[i][j], dp[i+1][bit(a2, a3, A[i+3]-'0')] + 1);
                dp[i][j] = min(dp[i][j], dp[i+1][bit(a2+k, a3, A[i+3]-'0')] + 1);
                dp[i][j] = min(dp[i][j], dp[i+1][bit(a2+k, a3+k, A[i+3]-'0')] + 1);
            }
            // -
            k = (a1-(B[i]-'0')+10)%10;

            if (k == 0) {
                dp[i][j] = min(dp[i][j], dp[i+1][bit(a2, a3, A[i+3]-'0')]);
            }
            else if (k <= 3) {
                dp[i][j] = min(dp[i][j], dp[i+1][bit(a2, a3, A[i+3]-'0')] + 1);
                dp[i][j] = min(dp[i][j], dp[i+1][bit(a2-k, a3, A[i+3]-'0')] + 1);
                dp[i][j] = min(dp[i][j], dp[i+1][bit(a2-k, a3-k, A[i+3]-'0')] + 1);
            }
        }
    }
    if (n==1) {
        cout<<dp[1][A[1]-'0']<<'\n';
        return 0;
    }
    if (n==2) {
        cout<<dp[1][A[1]-'0' + (A[2]-'0')*10]<<'\n';
        return 0;
    }
    cout<<dp[1][A[1]-'0' + (A[2]-'0')*10 + (A[3]-'0')*100]<<'\n';
    return 0;
}