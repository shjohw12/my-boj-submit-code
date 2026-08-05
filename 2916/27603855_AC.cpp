#include<bits/stdc++.h>
#define int long long
#define sz(x) (int)(x).size()
#define all(x) (x).begin(),(x).end()
#define pb push_back
#define x first
#define y second
using namespace std;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

int n;
int A[15];
int dp[15][360];
int ans[360];

void dfs(int idx, int angle) {
    if (idx == n) return;
    if (dp[idx][angle]) return;
    dp[idx][angle] = 1;
    ans[angle] = 1;
    dfs(idx+1, (angle+A[idx])%360);
    dfs(idx, (angle+A[idx])%360);
    dfs(idx+1, (angle-A[idx]+360)%360);
    dfs(idx, (angle-A[idx]+360)%360);
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    int k; cin>>n>>k;
    for (int i=0; i<n; i++) cin>>A[i];
    dfs(0, 0);
    while (k--) {
        int a; cin>>a;
        cout<<(ans[a] ? "YES" : "NO")<<'\n';
    }
    return 0;
}