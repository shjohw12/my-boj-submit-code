#include<bits/stdc++.h>
// #define int ll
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

    int S,T,_S,_T;
    vector<int> lv,work;
    vector<vector<edge>> adj,aadj;

    Dinic(int S, int T, int _S, int _T, int n) : S(S), T(T), _S(_S), _T(_T) {
        lv.resize(n+5); work.resize(n+5); aadj.resize(n+5);
    }

    void addedge(int st, int en, int cap) {
        aadj[st].push_back({en, cap, sz(aadj[en])});
        aadj[en].push_back({st, 0, sz(aadj[st])-1});

        // adj[st].push_back({en, cap, sz(adj[en])});
        // adj[en].push_back({st, cap, sz(adj[st])-1});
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
        adj = aadj;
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


    int TC; cin>>TC;
    for (int tc=1; tc<=TC; tc++) {
        cout<<"Case "<<tc<<": ";

        int n,cap; cin>>n>>cap;

        vector<pi> course(n);

        int need = 0;

        Dinic dinic(2*n+3, 2*n+4, 2*n+1, 2*n+2, 2*n+10);

        dinic.addedge(dinic.S, dinic._S, 0);
        dinic.addedge(dinic._T, dinic.T, 0);

        for (int i=0; i<n; i++) {
            cin>>course[i].first>>course[i].second;
            int k; cin>>k;
            k = (k + cap-1) / cap;
            need += k;
            dinic.addedge(i<<1, dinic.T, k);
            dinic.addedge(dinic.S, i<<1|1, k);
            dinic.addedge(dinic._S, i<<1, inf);
            dinic.addedge(i<<1|1, dinic._T, inf);
        }

        for (int i=0; i<n; i++) {
            for (int j=0; j<n; j++) {
                int a; cin>>a;
                if (i == j) continue;
                if (course[i].second + a < course[j].first) {
                    dinic.addedge(i<<1|1, j<<1, inf);
                }
            }
        }

        int here = -1;

        for (int le=1,ri=need; le<=ri;) {
            int mid = (le + ri) / 2;

            dinic.aadj[dinic.S][0].cap = dinic.aadj[dinic._T][0].cap = mid;

            if (dinic.solve() == need + mid) {
                here = mid;
                ri = mid - 1;
            }
            else {
                le = mid + 1;
            }
        }

        assert(~here);
        cout<<here<<'\n';
    }

    return 0;
}