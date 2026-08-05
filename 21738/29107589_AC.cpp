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

vector<int> adj[333'333];
int dist[333'333];

void dfs(int cur, int par=-1) {
    for (auto &nxt : adj[cur]) {
        if (nxt == par) continue;
        dist[nxt] = dist[cur] + 1;
        dfs(nxt, cur);
    }
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n,S,P; cin>>n>>S>>P;
    for (int i=1; i<n; i++) {
        int a,b; cin>>a>>b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    dfs(P);
    vector<int> v;
    for (int i=1; i<=S; i++) {
        v.push_back(dist[i]);
    }
    sort(all(v));

    cout<<n - (v[0] + v[1] + 1)<<'\n';


    return 0;
}