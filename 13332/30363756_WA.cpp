#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;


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
    ios::sync_with_stdio(0); cin.tie(0);

    int m,n,p,_p; cin>>m>>n>>p>>_p;

    Dinic dinic(25*m + n + 3, 25*m + n + 4, 25*m + n + 5);
    int _S = 25*m + n + 1;
    int _T = _S + 1;

    dinic.addedge(_T, _S, inf);

    int dmd = 0;

    for (int i=1; i<=n; i++) {
        int st = 25*m + i, en = _T;
        int q,_q; cin>>q>>_q;
        dmd += q;
        dinic.addedge(dinic.S, en, q);
        dinic.addedge(st, dinic.T, q);
        if (_q - q) {
            dinic.addedge(st, en, _q - q);
        }
    }

    for (int i=1; i<=m; i++) {
        int st = _S, en = 25*(i-1);
        dinic.addedge(dinic.S, en, p);
        dinic.addedge(st, dinic.T, p);
        dmd += p;
        if (_p - p) {
            dinic.addedge(st, en, _p - p);
        }

        int k; cin>>k;
        st = 25*(i-1);

        vector<bool> chk(n+5);

        for (int j=1; j<=k; j++) {
            en = 25*(i-1) + j;
            int d,r,_r; cin>>d>>r>>_r;
            if (_r - r + 1 > d) {
                int x = _r - r + 1 - d;
                dinic.addedge(st, en, x);
                for (int ii=r; ii<=_r; ii++) {
                    dinic.addedge(en, 25*m+ii, 1);
                    chk[ii] = 1;
                }
            }
            else {
                for (int ii=r; ii<=_r; ii++) {
                    chk[ii] = 1;
                }
            }
        }

        for (int j=1; j<=n; j++) {
            if (chk[j]) continue;
            en = 25*m + j;
            dinic.addedge(st, en, 1);
        }
    }

    if (dinic.solve() != dmd) {
        cout<<-1<<'\n';
        return 0;
    }

    cout<<1<<'\n';

    for (int i=1; i<=m; i++) {
        int st = 25*(i-1);
        vector<bool> chk(n+5);
        int cnt = n;
        for (auto [nxt,cap,ridx] : dinic.adj[st]) {
            if (25*m + 1 <= nxt && nxt <= 25*m + n && cap == 0) {
                chk[nxt - 25*m] = 1;
                --cnt;
            }
            else {
                for (auto [nnxt,ccap,rridx] : dinic.adj[nxt]) {
                    if (25*m + 1 <= nnxt && nnxt <= 25*m + n && ccap == 0) {
                        chk[nnxt - 25*m] = 1;
                        --cnt;
                    }
                }
            }
        }
        cout<<cnt<<' ';
        for (int j=1; j<=n; j++) {
            if (!chk[j]) cout<<j<<' ';
        }
        cout<<'\n';
    }

    return 0;
}