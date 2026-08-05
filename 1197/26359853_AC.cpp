#include<bits/stdc++.h>
#define int long long
#define sz(x) (int)(x).size()
#define all(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define mt make_tuple
#define x first
#define y second
using namespace std;
using pi = pair<int,int>;

const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

vector<pi> adj[10010];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    int n,m; cin>>n>>m;
    while (m--) {
        int a,b,c; cin>>a>>b>>c;
        adj[a].pb(mp(c,b));
        adj[b].pb(mp(c,a));
    }
    vector<bool> flag(n+5, 0);
    flag[1] = true;
    priority_queue<pi,vector<pi>,greater<pi> > pq;
    for (auto &i : adj[1]) {
        pq.push(i);
    }
    int res = 0;
    while (sz(pq)) {
        pi cur = pq.top(); pq.pop();
        if (flag[cur.y]) continue;
        flag[cur.y] = true;
        res += cur.x;
        for (auto &nxt : adj[cur.y]) {
            if (!flag[nxt.y]) pq.push(nxt);
        }
    }
    cout<<res<<'\n';
    return 0;
}