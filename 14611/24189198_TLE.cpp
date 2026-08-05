#include<bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define fi first
#define se second
using namespace std;
using pii = pair<int,int>;
using pp = pair<int, pii>;
const int dx[] = {-1,-1,-1,0,0,1,1,1};
const int dy[] = {-1,0,1,-1,1,-1,0,1};
const int inf = 1e18;

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n,m; cin>>n>>m;
    int A[303][303];
    vector<pp> adj[303][303];
    memset(A, -1, sizeof(A));
    for (int i=1; i<=n; i++) {
        for (int j=1; j<=m; j++) cin>>A[i][j];
    }

    for (int i=1; i<=n; i++) {
        for (int j=1; j<=m; j++) {
            if (A[i][j]==-1) continue;
            for (int k=0; k<8; k++) {
                int ii = i+dx[k], jj = j+dy[k];
                if (A[ii][jj]==-1) continue;
                adj[i][j].pb(mp(max(A[ii][jj],0LL), mp(ii,jj)));
            }
        }
    }

    int res = inf;

    for (int i=2; i<=n; i++) {
        if (A[i][1]==-1) continue;
        int dist[303][303];
        memset(dist, 0x3f, sizeof(dist));
        priority_queue<pp> pq;
        dist[i][1] = max(A[i][1], 0LL);
        pq.push(mp(max(A[i][1],0LL), mp(i,1)));
        while (zmrl(pq)) {
            pp cur = pq.top(); pq.pop();
            if (dist[cur.se.fi][cur.se.se] < cur.fi) continue;
            for (auto &nxt : adj[cur.se.fi][cur.se.se]) {
                if (dist[nxt.se.fi][nxt.se.se] > dist[cur.se.fi][cur.se.se]+nxt.fi) {
                    dist[nxt.se.fi][nxt.se.se] = dist[cur.se.fi][cur.se.se]+nxt.fi;
                    pq.push(mp(dist[nxt.se.fi][nxt.se.se], mp(nxt.se.fi, nxt.se.se)));
                }
            }
        }

        for (int j=2; j<=m; j++) res=min(res, dist[1][j]);
        for (int j=2; j<=n-1; j++) res=min(res, dist[j][m]);
    }

    for (int i=2; i<=m-1; i++) {
        if (A[n][i]==-1) continue;
        int dist[303][303];
        memset(dist, 0x3f, sizeof(dist));
        priority_queue<pp> pq;
        dist[n][i] = max(A[n][i], 0LL);
        pq.push(mp(max(A[n][i],0LL), mp(n,i)));
        while (zmrl(pq)) {
            pp cur = pq.top(); pq.pop();
            if (dist[cur.se.fi][cur.se.se] < cur.fi) continue;
            for (auto &nxt : adj[cur.se.fi][cur.se.se]) {
                if (dist[nxt.se.fi][nxt.se.se] > dist[cur.se.fi][cur.se.se]+nxt.fi) {
                    dist[nxt.se.fi][nxt.se.se] = dist[cur.se.fi][cur.se.se]+nxt.fi;
                    pq.push(mp(dist[nxt.se.fi][nxt.se.se], mp(nxt.se.fi, nxt.se.se)));
                }
            }
        }

        for (int j=2; j<=m; j++) res=min(res, dist[1][j]);
        for (int j=2; j<=n-1; j++) res=min(res, dist[j][m]);
    }

    cout<<(res==inf?-1:res)<<'\n';

    return 0;
}