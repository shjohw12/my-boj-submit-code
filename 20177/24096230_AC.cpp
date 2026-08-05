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
using pp = pair<pii, pii>;
const int minf = -1e14-1;

int n;
int tree[2020][2020];

int solve(int i, int j) {
    int ret = minf;
    for (; i>0; i-=(i&-i)) {
        for (int y=j; y>0; y-=(y&-y)) {
            ret = max(ret, tree[i][y]);
        }
    }
    return ret;
}

void update(int i, int j, int val) {
    for (; i<=n; i+=(i&-i)) {
        for (int y=j; y<=n; y+=(y&-y)) {
            tree[i][y]=max(tree[i][y], val);
        }
    }
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int m; cin>>n>>m;
    int A[2020][2020];
    vector<pp> query;
    for (int i=1; i<=n; i++) {
        cin>>A[n+1-i][i];
        query.pb(mp(mp(A[n+1-i][i], 0LL), mp(n+1-i, i)));
        for (int j=n+2-i; j<=n; j++) {
            query.pb(mp(mp(A[j][i]=A[j][i-1]+A[n+1-i][i], 0LL), mp(j, i)));
        }
    }
    for (int i=1; i<=n; i++) {
        for (int j=1; j<=n; j++) tree[i][j]=minf;
    }
    for (int i=1; i<=m; i++) {
        int s,e,u; cin>>s>>e>>u;
        query.pb(mp(mp(u, i), mp(s, e)));
    }
    sort(ahen(query));
    int res[250250];
    for (auto &cur : query) {
        if (cur.fi.se) {
            res[cur.fi.se] = solve(n+1-cur.se.fi, cur.se.se);
        }
        else {
            update(cur.se.fi, cur.se.se, cur.fi.fi);
        }
    }
    for (int i=1; i<=m; i++) {
        if (res[i]==minf) cout<<"NONE\n";
        else cout<<res[i]<<'\n';
    }
    return 0;
}