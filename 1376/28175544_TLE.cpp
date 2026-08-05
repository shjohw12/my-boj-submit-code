#pragma GCC optimize("Ofast")
#pragma GCC target("sse,sse2,sse3,ssse3,sse4,popcnt,abm,mmx,avx,tune=native")
#include<bits/extc++.h>
// #define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
#define pb push_back
#define x first
#define y second
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;
using namespace __gnu_pbds;
template<typename T>
using ordered_set = tree<T, null_type, less<T>, rb_tree_tag, tree_order_statistics_node_update>;
// order_of_key(k) : The number of items in a set that are strictly smaller than k
// find_by_order(k) : It returns an iterator to the k-th(0-based) element


vector<int> adj[100100];
ordered_set<int> se[100100];
vector<int> res;

void dfs(int cur) {
    res.pb(cur);
    for (auto &nxt : adj[cur]) {
        se[nxt].erase(cur);
    }
    while (sz(se[cur])) {
        int sz = sz(se[cur]);
        if (sz & 1) {
            auto it = se[cur].find_by_order(sz>>1);
            dfs(*it);
        }
        else {
            auto it = se[cur].begin();
            dfs(*it);
        }
    }
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n,m; cin>>n>>m;
    for (int tt=m; tt; tt--) {
        int a,b; cin>>a>>b;
        if (a == b) continue;
        adj[a].pb(b); adj[b].pb(a);
        se[a].insert(b); se[b].insert(a);
    }

    for (int i=1; i<=n; i++) {
        sort(all(adj[i]));
        adj[i].erase(unique(all(adj[i])), adj[i].end());
    }
    res.reserve(n);
    dfs(1);
    for (auto &i : res) cout<<i<<' ';
    cout<<'\n';

    return 0;
}