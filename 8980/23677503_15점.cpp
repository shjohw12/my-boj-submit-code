#include<bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n,c,m; cin>>n>>c>>m;
    vector<pii> adj[2020];
    while (m--) {
        int a,b,d; cin>>a>>b>>d;
        adj[a].pb({b,d});
    }
    for (int i=1; i<=n; i++) sort(ahen(adj[i]));

    int res=0, curc=0;
    priority_queue<pii, vector<pii>, greater<pii> > box;

    for (int i=1; i<=n; i++) {

        while (zmrl(box) && box.top().fi == i) {
            res += box.top().se;
            curc -= box.top().se;
            box.pop();
        }

        for (auto &cur : adj[i]) {
            if (curc+cur.se <= c) {
                box.push({cur.fi, cur.se});
                curc += cur.se;
            }
            else {
                bool flag = false;
                while (zmrl(box) && box.top().fi > cur.fi) {
                    if (cur.se < box.top().se) {
                        flag = true;
                        pii p = box.top(); box.pop();
                        p.se -= cur.se;
                        box.push(p); box.push(cur);
                        break;
                    }
                    curc += box.top().se; box.pop();
                }
                if (curc == c || flag) continue;
                box.push({cur.fi, min(c-curc, cur.se)});
                curc += min(c-curc, cur.se);
            }
        }
    }

    cout << res << '\n';

    return 0;
}