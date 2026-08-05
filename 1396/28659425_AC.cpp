#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
#define x first
#define y second
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

int par[100100];
int vtx[100100];
int up[100100];
int rnk[100100];
vector<pi> v[100100];


int Find(int x) {
    while (par[x] != x) x = par[x];
    return x;
}

void Union(int st, int en, int c) {
    st = Find(st), en = Find(en);
    if (st == en) return;
    if (rnk[st] > rnk[en]) swap(st, en);
    par[st] = en;
    vtx[en] += vtx[st];
    up[st] = c;
    if (rnk[st] == rnk[en]) rnk[en]++;
    v[en].push_back(pi(c, vtx[en]));
}

pi solve(int st, int en) {
    if (Find(st) != Find(en)) return pi(-1,-1);
    pi ret = pi(0, 0);
    while (st != en) {
        if (up[st] > up[en]) swap(st, en);
        ret.x = up[st];
        st = par[st];
    }

    ret.y = lower_bound(all(v[st]), pi(ret.x, 0))->y;

    return ret;
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n,m; cin>>n>>m;
    using ti = tuple<int,int,int>;
    vector<ti> edge(m);
    for (auto &[c,a,b] : edge) cin>>a>>b>>c;
    sort(all(edge));
    iota(par+1, par+n+1, 1);
    fill(vtx+1, vtx+n+1, 1);
    memset(up, 0x3f, sizeof up);
    for (auto &[c,a,b] : edge) {
        Union(a,b,c);
    }

    int q; cin>>q;

    while (q--) {
        int x,y; cin>>x>>y;
        pi ret = solve(x,y);
        if (!~ret.x) cout<<-1<<'\n';
        else {
            cout<<ret.x<<' '<<ret.y<<'\n';
        }
    }
    return 0;
}