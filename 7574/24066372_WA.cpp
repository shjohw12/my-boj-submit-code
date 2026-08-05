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
using pp = pair<pii, int>;

pp A[100100];
int sz;
int tree[300300<<1];

int res;
vector<int> adj[100100];
bool visited[100100];

int solve(int le, int ri) {
    int ret=0;
    for (le+=sz, ri+=sz; le<=ri; le>>=1, ri>>=1) {
        if (le&1) ret=max(ret, tree[le++]);
        if (~ri&1) ret=max(ret, tree[ri--]);
    }
    return ret;
}

void update(int idx, int val) {
    for (idx+=sz; idx; idx>>=1) {
        tree[idx]=val;
    }
}

void dfs(int cur) {
    visited[cur] = true;
    res=max(res, A[cur].fi.fi+A[cur].fi.se);
    for (auto &nxt : adj[cur]) {
        if (!visited[nxt]) dfs(nxt);
    }
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n,r; cin>>n>>r;
    vector<int> xzip, yzip;
    int st;
    for (int i=1; i<=n; i++) {
        cin>>A[i].fi.fi>>A[i].fi.se;
        A[i].se=i;
        xzip.pb(A[i].fi.fi); yzip.pb(A[i].fi.se);
        xzip.pb(A[i].fi.fi+r); yzip.pb(A[i].fi.se+r);
        xzip.pb(A[i].fi.fi-r); yzip.pb(A[i].fi.se-r);
    }
    sort(ahen(xzip));
    xzip.erase(unique(ahen(xzip)), xzip.end());
    sort(ahen(yzip));
    yzip.erase(unique(ahen(yzip)), yzip.end());
    int d; cin>>d;
    sort(A+1, A+n+1);
    st=A[1].se;
    sz = zmrl(yzip);
    for (int i=1; i<=n; i++) {
        int x=A[i].fi.fi;
        int y=A[i].fi.se;
        int Mid = lower_bound(ahen(yzip), y)-yzip.begin();
        int Down = lower_bound(ahen(yzip), y-r)-yzip.begin();
        int Top = lower_bound(ahen(yzip), y+r)-yzip.begin();
        int s = solve(Down, Mid);
        if (s && A[s].fi.fi+r>=x-d) {
            adj[A[s].se].pb(A[i].se);
            adj[A[i].se].pb(A[s].se);
        }
        s = solve(Mid+1, Top);
        if (s && A[s].fi.fi+r>=x-d) {
            adj[A[s].se].pb(A[i].se);
            adj[A[i].se].pb(A[s].se);
        }
        update(Mid, i);
    }
    sort(A+1, A+n+1, [](pp &P, pp &Q) {
        return P.fi.se<Q.fi.se;
    });
    sz = zmrl(xzip);
    for (int i=1; i<sz<<1; i++) tree[i]=0;
    for (int i=1; i<=n; i++) {
        int x=A[i].fi.fi;
        int y=A[i].fi.se;
        int Mid=lower_bound(ahen(xzip), x)-xzip.begin();
        int Left=lower_bound(ahen(xzip), x-r)-xzip.begin();
        int Right=lower_bound(ahen(xzip), x+r)-xzip.begin();
        int s = solve(Left, Mid);
        if (s && A[s].fi.se+r>=y-d) {
            adj[A[s].se].pb(A[i].se);
            adj[A[i].se].pb(A[s].se);
        }
        s = solve(Mid+1, Right);
        if (s && A[s].fi.se+r>=y-d) {
            adj[A[s].se].pb(A[i].se);
            adj[A[i].se].pb(A[s].se);
        }
        update(Mid, i);
    }
    dfs(st);
    cout<<res+2*r<<'\n';
    return 0;
}