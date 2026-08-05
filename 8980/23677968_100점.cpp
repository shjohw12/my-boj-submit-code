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
    multiset<pii> box;

    for (int i=1; i<=n; i++) {

        while (zmrl(box) && box.begin()->fi == i) {
            res += box.begin()->se;
            curc -= box.begin()->se;
            box.erase(box.begin());
        }

        for (auto &cur : adj[i]) {
            box.insert(cur);
            curc += cur.se;
        }

        while (curc > c) {
            if (prev(box.end())->se > curc-c) {
                pii p = *prev(box.end());
                box.erase(prev(box.end()));
                p.se -= curc-c;
                box.insert(p);
                curc = c;
                break;
            }
            curc -= prev(box.end())->se;
            box.erase(prev(box.end()));
        }

    }

    cout << res << '\n';

    return 0;
}