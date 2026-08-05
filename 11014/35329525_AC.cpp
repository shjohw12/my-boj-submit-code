#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

const int dx[] = { -1, -1, 0, 0, 1, 1 };
const int dy[] = { -1, 1, -1, 1, -1, 1 };


struct bimat {
    int n, m;
    vector<int> mata, matb, lv, work;

    vector<vector<int>> adj, adjb;

    bimat(int n, int m) : n(n), m(m), mata(n + 5), matb(m + 5), adj(vector<vector<int>>(n + 5)), adjb(vector<vector<int>>(m + 5)) {}


    void bfs() {
        lv = vector<int>(n + 5);

        vector<int> que;

        for (int i = 1; i < n; i++) {
            if (mata[i] == 0) {
                lv[i] = 1;
                que.push_back(i);
            }
        }

        for (int top = 0; top < sz(que); top++) {
            int cur = que[top];
            for (auto nxt : adj[cur]) {
                nxt = matb[nxt];
                if (nxt && lv[nxt] == 0) {
                    lv[nxt] = lv[cur] + 1;
                    que.push_back(nxt);
                }
            }
        }
    }

    bool dfs(int cur) {
        for (int &i = work[cur]; i < sz(adj[cur]); i++) {
            int v = adj[cur][i];
            int nxt = matb[v];

            if (nxt == 0 || (lv[nxt] == lv[cur] + 1 && dfs(nxt))) {
                matb[v] = cur;
                mata[cur] = v;
                return true;
            }
        }
        return false;
    }


    int operator()() {
        int ret = 0;
        while (1) {
            bfs();
            work = vector<int>(n + 5);
            int cnt = 0;
            for (int i = 1; i < n; i++) {
                if (!mata[i] && dfs(i)) {
                    ++cnt;
                }
            }
            if (cnt) {
                ret += cnt;
            }
            else {
                break;
            }
        }



        return ret;
    }
};



signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0);





    int TC; cin >> TC;
    while (TC--) {

        int n, m; cin >> n >> m;

        bimat mat(n * m + 1, n * m + 1);

        vector<string> a(n);
        for (auto &i : a) {
            cin >> i;
        }

        int all = 0;
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                all += a[i][j] != 'x';
            }
        }

        for (int i = 0; i < n; i++) {
            for (int j = 1; j < m; j += 2) {
                if (a[i][j] == 'x') {
                    continue;
                }
                int cur = i * m + j;
                for (int k = 0; k < 6; k++) {
                    int nx = i + dx[k], ny = j + dy[k];
                    if (nx >= 0 && nx < n && ny >= 0 && ny < m && a[nx][ny] != 'x') {
                        int nxt = nx * m + ny;
                        mat.adj[cur + 1].push_back(nxt + 1);
                    }
                }
            }
        }


        cout << all - mat() << '\n';
    }





    return 0;
}