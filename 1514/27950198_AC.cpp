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

int n;
char buf[105];
int A[105];
int B[105];
int dp[105][10][10][10][2];

int f(int x) {
    return (x+10)%10;
}

int dfs(int idx, int a, int b, int c, bool d) {
    if (idx == n+1) return 0;
    int &ret = dp[idx][a][b][c][d];
    if (~ret) return ret;
    ret = inf;
    if (f(A[idx] + a) == B[idx]) return ret = min(dfs(idx+1, b, c, 0, 0), dfs(idx+1, b, c, 0, 1));
    for (int i=1; i<=3; i++) {
        int ii = i*(d ? 1 : -1);
        ret = min(ret, dfs(idx, f(a+ii), b, c, d) + 1);
        ret = min(ret, dfs(idx, f(a+ii), f(b+ii), c, d) + 1);
        ret = min(ret, dfs(idx, f(a+ii), f(b+ii), f(c+ii), d) + 1);
    }
    return ret;
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    cin>>n;
    cin>>(buf+1);
    for (int i=1; i<=n; i++) {
        A[i] = buf[i] - '0';
    }
    cin>>(buf+1);
    for (int i=1; i<=n; i++) {
        B[i] = buf[i] - '0';
    }
    memset(dp, -1, sizeof dp);
    cout<<min(dfs(1, 0, 0, 0, 0), dfs(1, 0, 0, 0, 1))<<'\n';
    return 0;
}