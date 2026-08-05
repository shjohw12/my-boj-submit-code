#include <bits/stdc++.h>
#define int long long
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;

vector<int> adj[100100];
int tree[400400], cnt;
pii euler[200200];

void dfs(int cur) {
    euler[cur] = {++cnt, cnt};
    for (const auto &next : adj[cur]) {
        dfs(next);
        euler[cur].se = ++cnt;
    }
}

void update(int idx, int val) {
    for (idx+=cnt-1; idx>0; idx/=2) {
        tree[idx] += val;
    }
}

int solve(int le, int ri) {
    int ret = 0;
    for (le+=cnt-1, ri+=cnt-1; le<=ri; le/=2, ri/=2) {
        if (le&1) ret += tree[le++];
        if (~ri&1) ret += tree[ri--];
    }
    return ret;
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n,m; cin>>n>>m;
    for (int i=1; i<=n; i++) {
        int a; cin>>a;
        if (i==1) continue;
        adj[a].pb(i);
    }
    dfs(1);
    while (m--) {
        int type; cin>>type;
        if (type == 1) {
            int a,b; cin>>a>>b;
            for (const auto &next : adj[a]) {
                update(euler[next].fi, b);
            }
            continue;
        }
        int a; cin>>a;
        cout << solve(euler[a].fi+1, euler[a].se-1) << '\n';
    }
    return 0;
}