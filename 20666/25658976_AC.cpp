#include<bits/stdc++.h>
#define int long long
#define zmrl(x) signed((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define mt make_tuple
#define fi first
#define se second
using namespace std;
using pi = pair<int,int>;

const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

int n,m;
int C[100100];
vector<pi> adj[100100];
bool visited[100100];

signed main() {
    ios_base::sync_with_stdio(0); cin.tie(0);
    cin>>n>>m;
    for (int i=1; i<=n; i++) cin>>C[i];
    int p; cin>>p;
    for (int i=1; i<=p; i++) {
        int a,b,t; cin>>a>>b>>t;
        C[b] += t;
        adj[a].pb(mp(b, t));
    }
    priority_queue<pi, vector<pi>, greater<pi> > pq;
    for (int i=1; i<=n; i++) {
        pq.push(mp(C[i], i));
    }
    int res = 0;
    while (1) {
        pi cur = pq.top(); pq.pop();
        if (visited[cur.se]) continue;
        visited[cur.se] = true;
        res = max(res, cur.fi);
        if (!--m) break;
        for (auto &nxt : adj[cur.se]) {
            if (!visited[nxt.fi]) {
                pq.push(mp(C[nxt.fi]-=nxt.se, nxt.fi));
            }
        }
    }
    cout<<res<<'\n';
    return 0;
}