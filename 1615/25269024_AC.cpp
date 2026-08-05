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
const int minf = 0xc0c0c0c0c0c0c0c0;

int n;
int tree[2020<<1];

int solve(int le, int ri) {
    int ret = 0;
    for (le+=n-1, ri+=n-1; le<=ri; le>>=1, ri>>=1) {
        if (le&1) ret+=tree[le++];
        if (~ri&1) ret+=tree[ri--];
    }
    return ret;
}

void update(int idx) {
    for (idx+=n-1; idx; idx>>=1) tree[idx]-=1;
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int m; cin>>n>>m;
    vector<int> adj[2020];
    while (m--) {
        int a,b; cin>>a>>b;
        adj[a].pb(b);
        ++tree[b+n-1];
    }
    for (int i=n-1; i; i--) tree[i]=tree[i<<1]+tree[i<<1|1];
    int res = 0;
    for (int i=1; i<=n; i++) {
        sort(ahen(adj[i]));
        for (auto &nxt : adj[i]) {
            res += solve(1, nxt-1);
            update(nxt);
        }
    }
    cout<<res<<'\n';
    return 0;
}