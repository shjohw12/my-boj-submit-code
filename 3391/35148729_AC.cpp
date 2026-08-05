#include<bits/stdc++.h>
// #define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;


const int dx[] = { -2,-2,-1,-1,1,1,2,2 };
const int dy[] = { -1,1,-2,2,-2,2,-1,1 };


struct Bimatch {
    int n, m;
    vector<int> A, B, lv, work;
    vector<vector<int>> adj;

    Bimatch(int n, int m) : n(n), m(m), A(n + 5), B(m + 5), lv(n + 5), work(n + 5), adj(n + 5) {}

    void addedge(int st, int en) {
        assert(~st);
        assert(~en);
        adj[st].push_back(en);
    }

    bool bfs() {
        fill(all(lv), -1);
        queue<int> que;
        for (int i = 0; i < n; i++) {
            if (A[i] == -1) {
                lv[i] = 0;
                que.push(i);
            }
        }
        bool ret = false;
        while (sz(que)) {
            int cur = que.front(); que.pop();
            for (auto nxt : adj[cur]) {
                if (B[nxt] == -1) {
                    ret = true;
                }
                else if (lv[B[nxt]] == -1) {
                    lv[B[nxt]] = lv[cur] + 1;
                    que.push(B[nxt]);
                }
            }
        }
        return ret;
    }

    bool dfs(int cur) {
        for (int &i = work[cur]; i < sz(adj[cur]); i++) {
            int nxt = adj[cur][i];
            if (B[nxt] == -1 || (lv[B[nxt]] == lv[cur] + 1 && dfs(B[nxt]))) {
                A[cur] = nxt;
                B[nxt] = cur;
                return true;
            }
        }
        return false;
    }

    int solve() {
        int ret = 0;
        fill(all(A), -1);
        fill(all(B), -1);
        while (bfs()) {
            fill(all(work), 0);
            for (int i = 0; i < n; i++) {
                if (A[i] == -1 && dfs(i)) {
                    ++ret;
                }
            }
        }
        return ret;
    }
};



signed main() {
    ios::sync_with_stdio(0); cin.tie(0);




    int n, m; cin >> n >> m;

    vector<bool> chk(40040);

    while (m--) {
        int x, y; cin >> x >> y;
        --x, --y;
        chk[x * n + y] = true;
    }

    vector<int> s, t, sinv(40040, -1), tinv(40040, -1);

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            int cur = i * n + j;
            if (chk[cur]) {
                continue;
            }
            if ((i + j) % 2 == 0) {
                s.push_back(cur);
            }
            else {
                t.push_back(cur);
            }
        }
    }

    for (int i = 0; i < sz(s); i++) {
        sinv[s[i]] = i;
    }
    for (int i = 0; i < sz(t); i++) {
        tinv[t[i]] = i;
    }


    Bimatch mat(sz(s), sz(t));


    for (int i = 0; i < n; i++) {
        for (int j = i % 2 == 0 ? 0 : 1; j < n; j += 2) {
            int st = i * n + j;
            if (chk[st]) {
                continue;
            }

            for (int k = 0; k < 8; k++) {
                int ni = i + dx[k], nj = j + dy[k];
                int en = ni * n + nj;
                if (ni >= 0 && ni < n && nj >= 0 && nj < n && chk[en] == false) {
                    mat.addedge(sinv[st], tinv[en]);
                }
            }
        }
    }



    cout << sz(s) + sz(t) - mat.solve() << '\n';





    return 0;
}