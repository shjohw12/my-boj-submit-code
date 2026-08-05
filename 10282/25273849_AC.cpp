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

vector<pii> adj[10010];
int dist[10010];

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int TC; cin>>TC;
    for (int tc=1; tc<=TC; tc++) {
        int n,d,c; cin>>n>>d>>c;
        for (int i=1; i<=n; i++) adj[i].clear();
        while (d--) {
            int a,b,s; cin>>a>>b>>s;
            adj[b].pb(mp(s, a));
        }
        memset(dist, 0x3f, sizeof(int)*(n+5));
        priority_queue<pii, vector<pii>, greater<pii> > pq;
        dist[c] = 0;
        pq.push(mp(0,c));
        while (zmrl(pq)) {
            pii cur = pq.top(); pq.pop();
            if (dist[cur.se] != cur.fi) continue;
            for (auto &nxt : adj[cur.se]) {
                if (dist[nxt.se] > dist[cur.se] + nxt.fi) {
                    pq.push(mp(dist[nxt.se]=dist[cur.se]+nxt.fi, nxt.se));
                }
            }
        }
        int cnt=0, mmax=0;
        for (int i=1; i<=n; i++) {
            if (dist[i] != inf) {
                ++cnt;
                mmax = max(mmax, dist[i]);
            }
        }
        cout<<cnt<<' '<<mmax<<'\n';
    }
    return 0;
}