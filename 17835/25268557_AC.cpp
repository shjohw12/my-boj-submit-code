#include<bits/stdc++.h>
#define int long long
#define zmrl(x) signed((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define fi first
#define se second
using namespace std;
using pii = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

int dist[100100];
vector<pii> adj[100100];

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n,m,k; cin>>n>>m>>k;
    while (m--) {
        int a,b,c; cin>>a>>b>>c;
        adj[b].pb(mp(c,a));
    }
    memset(dist, 0x3f, sizeof(dist));
    priority_queue<pii, vector<pii>, greater<pii> > pq;
    while (k--) {
        int a; cin>>a;
        pq.push(mp(dist[a]=0, a));
    }
    while (zmrl(pq)) {
        pii cur = pq.top(); pq.pop();
        if (cur.fi != dist[cur.se]) continue;
        for (auto &nxt : adj[cur.se]) {
            if (dist[nxt.se] > dist[cur.se] + nxt.fi) {
                pq.push(mp(dist[nxt.se]=dist[cur.se]+nxt.fi, nxt.se));
            }
        }
    }
    int resd=-1, res;
    for (int i=1; i<=n; i++) {
        if (dist[i] > resd) {
            res=i;
            resd=dist[i];
        }
    }
    cout<<res<<'\n'<<resd<<'\n';
    return 0;
}