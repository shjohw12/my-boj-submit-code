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

int root[10010];

int Find(int x) {
    return root[x] == x ? x : root[x] = Find(root[x]);
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n,m; cin>>n>>m;
    using ti = tuple<int,int,int>;
    vector<ti> edge(m);
    for (auto &[c,a,b] : edge) cin>>a>>b>>c;
    sort(all(edge), greater<ti>());

    int st,en; cin>>st>>en;

    iota(root+1, root+n+1, 1);

    int res;
    for (auto &[c,a,b] : edge) {
        int fa = Find(a), fb = Find(b);
        if (fa == fb) continue;
        root[fa] = fb;
        res = c;
        if (Find(st) == Find(en)) break;
    }
    cout<<res<<'\n';


    return 0;
}