#include<bits/stdc++.h>
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;

int n, A[10010];
int dp[5005][5005];

int f(int x, int y) {
    if (n-x+1 == y) return 0;
    if (dp[x][y] >= 0) return dp[x][y];
    int &ret = dp[x][y];
    ret = min(A[x+y-1], A[n-y]);
    for (int i=x+y-2; i>=x; i--) {
        ret = min(ret, A[i]+f(i+1, x+y-1-i));
    }
    return ret;
}


int main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    cin>>n;
    for (int i=1; i<n; i++) cin>>A[i];
    A[n] = 0;
    memset(dp, -1, sizeof(dp));
    cout << f(1, n/2) << '\n';
    return 0;
}