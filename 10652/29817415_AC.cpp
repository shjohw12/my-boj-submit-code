#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;



signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int e1,e2,e3,n,m; cin>>e1>>e2>>e3>>n>>m;

    vector<vector<int>> adj(n+5);

    while (m--) {
        int a,b; cin>>a>>b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    vector<vector<int>> dist(3, vector<int>(n+5, inf));
    dist[0][1] = dist[1][2] = dist[2][n] = 0;

    for (int i=0; i<3; i++) {
        queue<int> que;
        if (i < 2) que.push(i+1);
        else que.push(n);
        while (sz(que)) {
            int cur = que.front(); que.pop();
            for (auto nxt : adj[cur]) {
                if (dist[i][nxt] > dist[i][cur] + 1) {
                    dist[i][nxt] = dist[i][cur] + 1;
                    que.push(nxt);
                }
            }
        }
    }

    int res = dist[2][1]*e1 + dist[2][2]*e2;

    for (int i=1; i<=n; i++) {
        res = min(res, dist[0][i]*e1 + dist[1][i]*e2 + dist[2][i]*e3);
    }

    cout<<res<<'\n';

    return 0;
}