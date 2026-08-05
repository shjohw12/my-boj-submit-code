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
using ti = tuple<int,int,bool>;
const int dx[] = {-1, 0, 0, 1};
const int dy[] = {0, -1, 1, 0};

const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

char A[505][505];
int dist[250250][2];
vector<ti> adj[250250][2];

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n,t,r,c; cin>>n>>t>>r>>c;
    --r; --c;
    for (int i=0; i<n; i++) cin>>A[i];
    vector<int> rinv[505], cinv[505];
    for (int i=0; i<n; i++) {
        for (int j=0; j<n; j++) {
            int st = i*n+j;
            adj[st][0].pb({t, st, 1});
            adj[st][1].pb({0, st, 0});
            for (int k=0; k<4; k++) {
                int ii = i+dx[k], jj = j+dy[k];
                if (ii<0 || ii>=n || jj<0 || jj>=n) continue;
                int en = ii*n+jj;
                adj[st][0].pb({1, en, 0});
            }
            if (A[i][j]=='#') {
                rinv[i].pb(j);
                cinv[j].pb(i);
            }
        }
    }
    for (int i=0; i<n; i++) {
        for (int j=0; j<n; j++) {
            int st = i*n+j;
            int idx = upper_bound(ahen(rinv[i]), j) - rinv[i].begin();
            if (idx < zmrl(rinv[i])) {
                int jj = rinv[i][idx];
                int en = i*n+jj;
                adj[st][1].pb({1, en, 1});
            }
            idx = upper_bound(ahen(cinv[j]), i) - cinv[j].begin();
            if (idx < zmrl(cinv[j])) {
                int ii = cinv[j][idx];
                int en = ii*n+j;
                adj[st][1].pb({1, en, 1});
            }
            idx = lower_bound(ahen(rinv[i]), j) - rinv[i].begin() - 1;
            if (idx >= 0) {
                int jj = rinv[i][idx];
                int en = i*n+jj;
                adj[st][1].pb({1, en, 1});
            }
            idx = lower_bound(ahen(cinv[j]), i) - cinv[j].begin() - 1;
            if (idx >= 0) {
                int ii = cinv[j][idx];
                int en = ii*n+j;
                adj[st][1].pb({1, en, 1});
            }
        }
    }
    priority_queue<ti, vector<ti>, greater<ti> > pq;
    memset(dist, 0x3f, sizeof(dist));
    dist[0][0] = 0;
    pq.push({0, 0, 0});
    while (zmrl(pq)) {
        auto [d, cur, w] = pq.top(); pq.pop();
        if (dist[cur][w] != d) continue;
        for (auto &[nxtd, nxt, ww] : adj[cur][w]) {
            if (dist[nxt][ww] > dist[cur][w] + nxtd) {
                pq.push({dist[nxt][ww] = dist[cur][w]+nxtd, nxt, ww});
            }
        }
    }
    int en = r*n+c;
    cout<<min(dist[en][0], dist[en][1])<<'\n';
    return 0;
}