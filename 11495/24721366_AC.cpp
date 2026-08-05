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
const int dx[] = {-1, 0, 1, 0};
const int dy[] = {0, -1, 0, 1};
const int inf = 1e9;

struct edge {
    int vtx, cap, ridx;
};

int n,m;
int T;
vector<edge> adj[2525];
int lv[2525], work[2525];

bool bfs() {
    memset(lv, -1, sizeof(int)*(n*m+5));
    queue<int> q;
    q.push(0); lv[0] = 0;
    while (zmrl(q)) {
        int cur = q.front(); q.pop();
        for (auto &nxt : adj[cur]) {
            if (lv[nxt.vtx] != -1 || !nxt.cap) continue;
            lv[nxt.vtx] = lv[cur]+1;
            q.push(nxt.vtx);
        }
    }
    return lv[T] != -1;
}

int dfs(int cur, int curflow) {
    if (cur == T) return curflow;
    for (int &i=work[cur]; i<zmrl(adj[cur]); i++) {
        int vtx = adj[cur][i].vtx;
        int &cap = adj[cur][i].cap;
        int &rcap = adj[vtx][adj[cur][i].ridx].cap;
        if (!cap || lv[vtx] != lv[cur] + 1) continue;
        int ret = dfs(vtx, min(curflow, cap));
        if (ret > 0) {
            cap -= ret;
            rcap += ret;
            return ret;
        }
    }
    return 0;
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int TC; cin>>TC;
    int A[55][55];
    for (int tc=1; tc<=TC; tc++) {
        cin>>n>>m;
        T = n*m+1;
        for (int i=0; i<=n*m+1; i++) adj[i].clear();
        int res = 0;
        for (int i=1; i<=n; i++) {
            for (int j=1; j<=m; j++) {
                cin>>A[i][j];
                res+=A[i][j];
            }
        }
        for (int i=1; i<=n; i++) {
            for (int j=i&1?2:1; j<=m; j+=2) {
                for (int k=0; k<4; k++) {
                    int ii = i+dx[k], jj = j+dy[k];
                    if (ii==0 || jj==0 || ii==n+1 || jj==m+1) continue;
                    int st = (i-1)*m + j, en = (ii-1)*m + jj;
                    adj[st].pb({en, inf, zmrl(adj[en])});
                    adj[en].pb({st, 0, zmrl(adj[st])-1});
                }
            }
        }
        for (int i=1; i<=n; i++) {
            for (int j=1; j<=m; j++) {
                int idx = (i-1)*m + j;
                if ((i+j)&1) {
                    adj[0].pb({idx, A[i][j], zmrl(adj[idx])});
                    adj[idx].pb({0, 0, zmrl(adj[0])-1});
                }
                else {
                    adj[idx].pb({T, A[i][j], zmrl(adj[T])});
                    adj[T].pb({idx, 0, zmrl(adj[idx])-1});
                }
            }
        }
        while (bfs()) {
            memset(work, 0, sizeof(int)*(n*m+5));
            while (1) {
                int ret = dfs(0, inf);
                if (!ret) break;
                res -= ret;
            }
        }
        cout<<res<<'\n';
    }
    return 0;
}