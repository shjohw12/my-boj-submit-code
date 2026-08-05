#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;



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

        vector<bool> chka(n + 5), chkb(m + 5);

        // unmatching에서 시작해서 unmatch - match - ... 간선을 따라가면서 반대편 정점 모으기

        vector<bool> visa(n + 5), visb(m + 5);
        vector<int> a, b;

        function<void(int, vector<vector<int>> &, vector<int> &, vector<int> &, vector<bool> &, vector<int> &, vector<bool> &)> findmatch = [&](int cur, vector<vector<int>> &myadj, vector<int> &mymatch, vector<int> &youmatch, vector<bool> &vis, vector<int> &my, vector<bool> &chk) {
            if (vis[cur]) {
                return;
            }
            vis[cur] = true;

            for (auto nxt : myadj[cur]) {
                if (nxt != mymatch[cur]) {
                    if (chk[nxt] == false) {
                        chk[nxt] = true;
                        my.push_back(nxt);
                        if (youmatch[nxt] != 0) {
                            findmatch(youmatch[nxt], myadj, mymatch, youmatch, vis, my, chk);
                        }

                    }
                }
            }
        };


        for (int i = 1; i < n; i++) {
            if (mata[i] == 0) {
                findmatch(i, adj, mata, matb, visa, b, chkb);
            }
        }

        for (int i = 1; i < m; i++) {
            if (matb[i] == 0) {
                findmatch(i, adjb, matb, mata, visb, a, chka);
            }
        }

        // sort(all(a));
        // a.erase(unique(all(a)), a.end());

        // sort(all(b));
        // b.erase(unique(all(b)), b.end());


        assert(ret == sz(a) + sz(b));


        return ret;
    }
};



signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0);


    int n, k; cin >> n >> k;

    bimat mat(n + 1, n + 1);
    while (k--) {
        int a, b; cin >> a >> b;
        mat.adj[a].push_back(b);
        mat.adjb[b].push_back(a);
    }


    cout << mat() << '\n';



    return 0;
}