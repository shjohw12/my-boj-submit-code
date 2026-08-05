#include <bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;
using pp = pair<pii, pii>;
using ppp = pair<int, pp>;
const int inf = 1e18;

int xtree[200200], ytree[200200];
vector<int> xzip, yzip;

int getidx(int x, vector<int> &v) {
    return lower_bound(ahen(v), x) - v.begin();
}

int getidx2(int x, vector<int> &v) {
    return upper_bound(ahen(v), x) - v.begin() - 1;
}

void update(int idx, int val, int *T, vector<int> &v) {
    idx += zmrl(v);
    T[idx] = min(T[idx], val);
    for (idx/=2; idx>0; idx/=2) {
        T[idx] = min(T[idx*2], T[idx*2+1]);
    }
}

int solve(int le, int ri, int *T, vector<int> &v) {
    int ret = inf;
    for (le+=zmrl(v), ri+=zmrl(v); le<=ri; le/=2, ri/=2) {
        if (le&1) ret = min(ret, T[le++]);
        if (~ri&1) ret = min(ret, T[ri--]);
    }
    return ret;
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int TC; cin>>TC;
    for (int tc=1; tc<=TC; tc++) {
        xzip.clear(); yzip.clear();
        int n,m; cin>>n>>n>>m;
        vector<ppp> bship;
        for (int i=1; i<=n; i++) {
            int x1,y1,x2,y2,w; cin>>x1>>y1>>x2>>y2>>w;
            bship.pb({w, {{min(x1, x2), min(y1, y2)}, {max(x1, x2), max(y1, y2)}}});
        }
        sort(ahen(bship), greater<ppp>());
        vector<pii> query;
        for (int i=0; i<m; i++) {
            int a,b; cin>>a>>b;
            query.pb({a, b});
            if (b) xzip.pb(a);
            else yzip.pb(a);
        }
        sort(ahen(xzip));
        xzip.erase(unique(ahen(xzip)), xzip.end());
        sort(ahen(yzip));
        yzip.erase(unique(ahen(yzip)), yzip.end());
        for (int i=1; i<2*zmrl(xzip); i++) xtree[i] = inf;
        for (int i=1; i<2*zmrl(yzip); i++) ytree[i] = inf;
        for (int i=0; i<zmrl(query); i++) {
            if (query[i].se) {
                int idx = getidx(query[i].fi, xzip);
                update(idx, i, xtree, xzip);
            }
            else {
                int idx = getidx(query[i].fi, yzip);
                update(idx, i, ytree, yzip);
            }
        }
        int res[100100];
        for (int i=0; i<m; i++) res[i] = 0;
        for (auto &cur : bship) {
            int x1 = cur.se.fi.fi, x2 = cur.se.se.fi, y1 = cur.se.fi.se, y2 = cur.se.se.se;
            int le = getidx(x1, xzip), ri = getidx2(x2, xzip);
            int r = solve(le, ri, xtree, xzip);
            le = getidx(y1, yzip), ri = getidx2(y2, yzip);
            r = min(r, solve(le, ri, ytree, yzip));
            if (r < inf && !res[r]) res[r] = cur.fi;
        }
        for (int i=0; i<m; i++) cout << res[i] << '\n';
    }
    return 0;
}