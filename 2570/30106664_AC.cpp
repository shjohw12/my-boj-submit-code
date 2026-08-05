#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

bool grid[105][105];

struct Bimatch {
    int n,m;
    vector<int> A,B;
    vector<vector<int>> adj;
    vector<bool> vis;

    Bimatch(int n, int m) : n(n), m(m) {
        A.resize(n+5); B.resize(m+5);
        adj.resize(n+5); vis.resize(n+5);
    }

    void addedge(int st, int en) {
        adj[st].push_back(en);
    }

    bool dfs(int cur) {
        vis[cur] = 1;
        for (auto nxt : adj[cur]) {
            if (B[nxt] == -1 || (!vis[B[nxt]] && dfs(B[nxt]))) {
                A[cur] = nxt;
                B[nxt] = cur;
                return 1;
            }
        }
        return 0;
    }

    int solve() {
        fill(all(A), -1);
        fill(all(B), -1);
        int ret = 0;
        for (int i=0; i<n; i++) {
            if (A[i] == -1) {
                fill(all(vis), 0);
                if (dfs(i)) ++ret;
            }
        }
        return ret;
    }
};


signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    memset(grid, -1, sizeof(grid));

    int n,m; cin>>n>>m;

    for (int i=1; i<=n; i++) {
        for (int j=1; j<=n; j++) {
            grid[i][j] = 0;
        }
    }

    while (m--) {
        int a,b; cin>>a>>b;
        grid[a][b] = 1;
    }

    using pii = pair<pi,pi>;

    map<pii,int> ma1;
    map<pii,int> ma2;

    Bimatch bi(n*n, n*n);

    for (int i=1; i<=n; i++) {
        for (int j=1; j<=n; j++) {

            if (grid[i][j]) continue;

            int ii=i-1, jj=j-1;

            for (;; ii--, jj--) {
                if (grid[ii][jj]) {
                    ii++, jj++;
                    break;
                }
            }

            pi L = pi(ii, jj);

            ii=i+1, jj=j+1;

            for (;; ii++, jj++) {
                if (grid[ii][jj]) {
                    ii--, jj--;
                    break;
                }
            }

            pi R = pi(ii, jj);

            auto it = ma1.find(pii(L,R));

            int lidx;

            if (it == ma1.end()) {
                lidx = ma1[pii(L,R)] = sz(ma1);
            }
            else lidx = it->second;


            ii=i-1, jj=j+1;

            for (;; ii--, jj++) {
                if (grid[ii][jj]) {
                    ii++, jj--;
                    break;
                }
            }

            L = pi(ii,jj);

            ii=i+1, jj=j-1;

            for (;; ii++, jj--) {
                if (grid[ii][jj]) {
                    ii--, jj++;
                    break;
                }
            }

            R = pi(ii,jj);

            it = ma2.find(pii(L,R));

            int ridx;

            if (it == ma2.end()) {
                ridx = ma2[pii(L,R)] = sz(ma2);
            }
            else ridx = it->second;

            bi.addedge(lidx, ridx);

        }
    }

    cout<<bi.solve()<<'\n';



    return 0;
}