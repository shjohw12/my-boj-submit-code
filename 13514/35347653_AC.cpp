#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;






vector<int> adj[100100];
int in[100100];
int out[100100];
int dist[100100];
int table[20][200200];
int num = 0;


void dfs(int cur, int p = -1) {
    ++num;
    in[cur] = num;
    for (auto nxt : adj[cur]) {
        if (nxt == p) {
            continue;
        }
        dist[nxt] = dist[cur] + 1;
        dfs(nxt, cur);
    }
    ++num;
    out[cur] = num;
}


int rmq(int a, int b) {
    int lg = __lg(b - a + 1);
    return min(table[lg][a], table[lg][b - (1 << lg) + 1]);
}

int getdist(int a, int b) {
    if (in[a] > in[b]) {
        swap(a, b);
    }

    if (out[b] <= out[a]) {
        return dist[b] - dist[a];
    }

    int lcadist = rmq(out[a], in[b]) - 1;

    return dist[a] + dist[b] - 2 * lcadist;
}


struct heapset {
    priority_queue<int, vector<int>, greater<int>> pq, ers;

    void push(int x) {
        pq.push(x);
    }

    void erase(int x) {
        ers.push(x);
    }

    int realsize() {
        return sz(pq) - sz(ers);
    }

    int top() {
        while (sz(pq) && sz(ers) && pq.top() == ers.top()) {
            pq.pop(); ers.pop();
        }
        return pq.top();
    }
};



// 센트로이드 트리에서 z=lca(x,y) 라 할 때, 원본 트리에서 x에서 y까지의 경로는 z를 지나간다
// 노드 v에서 다른 노드까지의 경로는 센트로이드 트리에서 v의 조상(v 포함)들을 기준으로 분리되므로 모든 경로를 O(lgN)개로 표현할 수 있다
struct CentroidDecomposition {
    vector<vector<int>> tree;
    vector<vector<int>> CentTree; // result of Centroid Tree
    vector<bool> vis;
    vector<int> sub; // size of subtree

    vector<int> par;
    vector<heapset> dp;


    int tot;
    CentroidDecomposition(int N) {
        tree.resize(N + 5);
        CentTree.resize(N + 5);
        vis.resize(N + 5);
        sub.resize(N + 5);
        par.resize(N + 5);
        dp.resize(N + 5);
    }
    void get_sz(int cur, int prev) {
        sub[cur] = 1;
        for (int i = 0; i < tree[cur].size(); i++) {
            int nxt = tree[cur][i];
            if (!vis[nxt] && nxt != prev) {
                get_sz(nxt, cur);
                sub[cur] += sub[nxt];
            }
        }
    }
    int get_cen(int cur, int prev) {
        for (int i = 0; i < tree[cur].size(); i++) {
            int nxt = tree[cur][i];
            if (!vis[nxt] && nxt != prev && sub[nxt] > tot / 2)
                return get_cen(nxt, cur);
        }
        return cur;
    }
    int decomp(int cur, int prev) {
        get_sz(cur, prev);
        tot = sub[cur];
        int cen = get_cen(cur, prev);
        vis[cen] = true;
        for (int i = 0; i < tree[cen].size(); i++) {
            int nxt = tree[cen][i];
            int nxtcen;
            if (!vis[nxt] && nxt != prev) {
                nxtcen = decomp(nxt, cen);
                par[nxtcen] = cen;
                CentTree[cen].push_back(nxtcen);
                // CentTree[nxtcen].push_back(cen);
            }
        }
        return cen;
    }
};



int Color[100100];



signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0);



    int n; cin >> n;

    CentroidDecomposition cent(n);

    for (int i = 1; i < n; i++) {
        int a, b; cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
        cent.tree[a].push_back(b);
        cent.tree[b].push_back(a);
    }

    dfs(1);

    for (int i = 1; i <= n; i++) {
        table[0][in[i]] = table[0][out[i]] = dist[i];
    }

    for (int i = 1; i < 20; i++) {
        for (int j = 1; j <= num; j++) {
            table[i][j] = table[i - 1][j];
            if (j + (1 << (i - 1)) <= num) {
                table[i][j] = min(table[i][j], table[i - 1][j + (1 << (i - 1))]);
            }
        }
    }

    int root = cent.decomp(1, -1);

    int Q; cin >> Q;
    while (Q--) {
        int t, x; cin >> t >> x;

        if (t == 1) {
            // 추가
            if (Color[x] == 0) {
                for (int i = x;; i = cent.par[i]) {
                    cent.dp[i].push(getdist(x, i));
                    if (i == root) {
                        break;
                    }
                }
            }
            // 제거
            else {
                for (int i = x;; i = cent.par[i]) {
                    cent.dp[i].erase(getdist(i, x));
                    if (i == root) {
                        break;
                    }
                }
            }
            Color[x] ^= 1;
        }

        else if (t == 2) {
            int res = inf;

            for (int i = x;; i = cent.par[i]) {
                if (cent.dp[i].realsize() > 0) {
                    res = min(res, cent.dp[i].top() + getdist(i, x));
                }

                if (i == root) {
                    break;
                }
            }

            if (res == inf) {
                res = -1;
            }

            cout << res << '\n';
        }
        else {
            throw;
        }
    }






    return 0;
}