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

int dp[1000100];
int mindiv[1000100];
set<int> cycle;

int dfs(int cur, int root) {
    if (dp[cur] >= 0) return dp[cur];
    if (cycle.count(cur)) return 0;
    cycle.insert(cur);
    int nxt = 0, tmp = cur;
    while (tmp>0) {
        int r = tmp%10;
        nxt += r*r;
        tmp/=10;
    }
    return dp[cur] = dfs(nxt, root);
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n; cin>>n;
    for (int i=2; i<=n; i+=2) mindiv[i] = 2;
    for (int i=3; i<=n; i+=2) {
        if (mindiv[i]) continue;
        mindiv[i] = i;
        for (int j=i*i; j<=n; j+=i*2) mindiv[j] = i;
    }
    memset(dp, -1, sizeof(dp));
    dp[1] = 1;
    for (int i=2; i<=n; i++) {
        if (mindiv[i] != i) continue;
        cycle.clear();
        if (dfs(i, i)) printf("%lld\n", i);
    }
    return 0;
}