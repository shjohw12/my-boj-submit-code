#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;





signed main() {
    ios::sync_with_stdio(0); cin.tie(0);


    int n; cin >> n;

    vector<pi> adj(n + 5);

    for (int i = 1; i < n; i++) {
        int x, y, a; cin >> x >> y >> a;
        if (adj[x].first) adj[x].second = y;
        else adj[x].first = y;

        if (adj[y].first) adj[y].second = x;
        else adj[y].first = x;
    }

    int leaf = -1;

    for (int i = 1; i <= n; i++) {
        if (adj[i].second == 0) {
            leaf = i;
            break;
        }
    }

    assert(~leaf);

    vector<bool> v(n + 5);
    int par = -1;

    for (int i = leaf, j = 0, k = n - 1; k >= 0; j++, k--) {
        if (j & 1 || k & 1) v[i] = 1;
        int ii = i;
        if (adj[i].first == par) i = adj[i].second;
        else i = adj[i].first;
        par = ii;
    }

    for (int i = 1; i <= n; i++) {
        if (v[i]) cout << "Zeze" << '\n';
        else cout << "Portuga" << '\n';
    }


    return 0;
}