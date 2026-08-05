#include <bits/stdc++.h>
#define int long long
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;

int par[200200], Set[200200];

int Find(int a) {
    if (Set[a] == a) return a;
    return Set[a] = Find(Set[a]);
}

void Union(int a, int b) {
    a = Find(a), b = Find(b);
    if (a != b) Set[a] = b;
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n,m; cin>>n>>m;
    for (int i=2; i<=n; i++) {
        int a; cin>>a;
        par[i] = a;
    }
    m+=n-1;
    vector <pii> query;
    while (m--) {
        int x; cin>>x;
        if (x) {
            int a,b; cin>>a>>b;
            query.pb({a, b});
        }
        else {
            int a; cin>>a;
            query.pb({a, 0});
        }
    }
    for (int i=1; i<=n; i++) Set[i] = i;
    reverse(query.begin(), query.end());
    vector <bool> res;
    for (const auto &cur : query) {
        if (cur.se) {
            if (Find(cur.fi) == Find(cur.se)) res.pb(true);
            else res.pb(false);
            continue;
        }
        Union(cur.fi, par[cur.fi]);
    }
    reverse(res.begin(), res.end());
    for (const auto &cur : res) cout << (cur ? "YES" : "NO") << '\n';
    return 0;
}