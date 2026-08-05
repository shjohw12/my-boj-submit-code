#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

int A[205][205];
bool B[205][205];

struct Dinic {
    struct edge {
        int nxt,cap,ridx;
    };

    int S,T;
    vector<int> lv,work;
    vector<vector<edge>> adj;

    Dinic(int S, int T, int n) : S(S), T(T) {
        lv.resize(n+5); work.resize(n+5); adj.resize(n+5);
    }

    void addedge(int st, int en, int cap) {
        adj[st].push_back({en, cap, sz(adj[en])});
        adj[en].push_back({st, 0, sz(adj[st])-1});
    }

    bool bfs() {
        fill(all(lv), -1);
        queue<int> que;
        lv[S] = 0; que.push(S);
        while (sz(que)) {
            int cur = que.front(); que.pop();
            for (auto &[nxt,cap,ridx] : adj[cur]) {
                if (lv[nxt] != -1 || cap == 0) continue;
                lv[nxt] = lv[cur] + 1;
                que.push(nxt);
            }
        }
        return lv[T] != -1;
    }

    int dfs(int cur, int flow) {
        if (cur == T) return flow;
        for (int &i=work[cur]; i<sz(adj[cur]); i++) {
            auto &[nxt,cap,ridx] = adj[cur][i];
            if (lv[nxt] != lv[cur] + 1 || cap == 0) continue;
            int &rcap = adj[nxt][ridx].cap;
            int ret = dfs(nxt, min(flow, cap));
            if (ret) {
                cap -= ret;
                rcap += ret;
                return ret;
            }
        }
        return 0;
    }

    int solve() {
        int ret = 0;
        while (bfs()) {
            fill(all(work), 0);
            for (int flow = dfs(S, inf); flow; flow = dfs(S, inf)) {
                ret += flow;
            }
        }
        return ret;
    }
};

signed main() {
    // ios::sync_with_stdio(0); cin.tie(0);

    int n,m; scanf("%lld%lld",&n,&m);

    for (int i=1; i<=n+1; i++) {
        for (int j=1; j<=m+1; j++) {
            if (i==n+1 && j==m+1) break;
            int a,b; scanf("%lld.%lld", &a,&b);
            A[i][j] = a, B[i][j] = b;
        }
    }

    Dinic dinic(0,1,2*n*m+n+m+5);

    int _S = 2*n*m+n+m+4;
    int _T = _S + 1;

    dinic.addedge(_T,_S,inf);

    for (int i=1; i<=n; i++) {
        for (int j=1; j<=m; j++) {
            int x = (i-1)*m + j;
            if (B[i][j]) {
                dinic.addedge(x<<1, x<<1|1, 1);
            }
            dinic.addedge(x<<1, dinic.T, A[i][j]);
            dinic.addedge(dinic.S, x<<1|1, A[i][j]);
        }
    }

    for (int i=1; i<=n; i++) {
        int x = 2*n*m + 1 + i;
        dinic.addedge(_S, dinic.T, A[i][m+1]);
        dinic.addedge(dinic.S, x, A[i][m+1]);
        if (B[i][m+1]) {
            dinic.addedge(_S, x, 1);
        }

        for (int j=1; j<=m; j++) {
            int y = (i-1)*m + j;
            dinic.addedge(x, y<<1, inf);
        }
    }

    for (int j=1; j<=m; j++) {
        int x = 2*n*m + 1 + n + j;
        dinic.addedge(x, dinic.T, A[n+1][j]);
        dinic.addedge(dinic.S, _T, A[n+1][j]);
        if (B[n+1][j]) {
            dinic.addedge(x, _T, 1);
        }
        for (int i=1; i<=n; i++) {
            int y = (i-1)*m + j;
            dinic.addedge(y<<1|1, x, inf);
        }
    }

    dinic.solve();

    for (int i=1; i<=n; i++) {
        for (int j=1; j<=m; j++) {
            int x = (i-1)*m + j;
            if (!B[i][j]) continue;
            for (auto [nxt,cap,ridx] : dinic.adj[x<<1]) {
                if (cap == 0 && nxt == (x<<1|1)) {
                    ++A[i][j];
                    break;
                }
            }
        }
    }

    for (auto [nxt,cap,ridx] : dinic.adj[_S]) {
        if (cap == 0 && 2*n*m + 1 + 1 <= nxt && nxt <= 2*n*m + 1 + n) {
            int x = nxt - 2*n*m - 1;
            ++A[x][m+1];
        }
    }

    for (int j=1; j<=m; j++) {
        int x = 2*n*m + 1 + n + j;
        for (auto [nxt,cap,ridx] : dinic.adj[x]) {
            if (cap == 0 && nxt == _T) {
                ++A[n+1][j];
            }
        }
    }


    for (int i=1; i<=n+1; i++) {
        for (int j=1; j<=m+1; j++) {
            if (i == n+1 && j == m+1) break;
            printf("%lld ", A[i][j]);
        }
        printf("\n");
    }

    return 0;
}