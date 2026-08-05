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
            curc -= box.top().se;
            box.pop();
        }

        for (auto &cur : adj[i]) {
            if (curc == c) break;
            if (curc+cur.se <= c) {
                res += cur.se;
                box.push({cur.fi, cur.se});
                curc += cur.se;
            }
            else {
                res += c-curc;
                box.push({cur.fi, c-curc});
                curc = c;
            }
        }
    }

    cout << res << '\n';

    return 0;
}