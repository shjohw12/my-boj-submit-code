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

int C[100100];
int par[100100];
set<int> se[100100];
int root[100100];

int Find(int x) {
    return root[x] == x ? x : root[x] = Find(root[x]);
}

void Union(int x, int y) {
    x = Find(x), y = Find(y);
    if (x == y) return;
    if (sz(se[x]) > sz(se[y])) swap(x, y);
    root[x] = y;
    se[y].insert(all(se[x]));
}


signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n,q; cin>>n>>q;
    vector<pi> edge(n-1);
    for (int i=0; i<n-1; i++) {
        cin>>par[i+2];
        edge[i] = pi(i+2, par[i+2]);
    }
    for (int i=1; i<=n; i++) cin>>C[i];

    q+=n-1;
    vector<pi> query(q);
    for (auto &[a,b] : query) cin>>a>>b;
    reverse(all(query));
    vector<int> res;
    iota(root+1, root+n+1, 1);
    for (int i=1; i<=n; i++) {
        se[i].insert(C[i]);
    }
    for (auto &[type, a] : query) {
        if (type == 1) {
            Union(a, par[a]);
        }
        else {
            res.push_back(sz(se[Find(a)]));
        }
    }

    reverse(all(res));
    for (auto &i : res) cout<<i<<'\n';
    return 0;
}