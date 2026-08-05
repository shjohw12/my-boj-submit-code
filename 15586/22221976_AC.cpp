#include <bits/stdc++.h>
#define int long long
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;
using pp = pair<int, pii>;

int Set[100100], setnum[100100];

int Find(int x) {
    return (Set[x] == x ? x : Set[x] = Find(Set[x]));
}

void Union(int x, int y) {
    x = Find(x), y = Find(y);
    if (x != y) {
        Set[x] = y;
        setnum[y] += setnum[x];
    }
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n,m; cin>>n>>m;
    set<pp, greater<pp> > s;
    for (int i=1; i<n; i++) {
        int a,b,c; cin>>a>>b>>c;
        s.insert({c, {a,b}});
        Set[i] = i;
        setnum[i] = 1;
    }
    Set[n] = n;
    setnum[n] = 1;
    vector<pp> query;
    for (int i=1; i<=m; i++) {
        int k,v; cin>>k>>v;
        query.pb({k, {v, i}});
    }
    sort(query.begin(), query.end(), greater<pp>());
    vector<pii> res;
    for (auto &cur : query) {
        while (s.size() && s.begin()->fi >= cur.fi) {
            Union(s.begin()->se.fi, s.begin()->se.se);
            s.erase(s.begin());
        }
        res.pb({cur.se.se, setnum[Find(cur.se.fi)]-1});
    }
    sort(res.begin(), res.end());
    for (auto &cur : res) cout << cur.se << '\n';
    return 0;
}