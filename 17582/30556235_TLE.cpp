#pragma GCC optimize("Ofast,unroll-loops")
#pragma GCC target("sse,sse2,sse3,ssse3,sse4,popcnt,abm,mmx,avx,avx2,fma,tune=native")
#include<bits/stdc++.h>
// #define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;


using bs = bitset<300>;
int n;
int cnt;
int w;

void dfs(int cur, vector<bs> &adj, vector<vector<int>> &wei, bs &flip, bs &vis, int par = -1) {
    vis.set(cur);
    ++cnt;

    bs aadj = (flip[cur] ? (~adj[cur]) : adj[cur]) ^ flip;

    int nxt = aadj._Find_first();

    while (nxt < n) {
        if (nxt == par) {
            nxt = aadj._Find_next(nxt);
            continue;
        }
        // cycle
        if (vis[nxt]) {
            cnt = -1;
            return;
        }
        w += wei[cur][nxt];
        dfs(nxt, adj, wei, flip, vis, cur);
        if (cnt == -1) return;
        nxt = aadj._Find_next(nxt);
    }
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    while (1) {
        cin>>n;
        if (n == 0) break;

        vector<bs> adj(n);
        vector<vector<int>> wei(n, vector<int>(n));

        for (int i=0; i<n; i++) {
            for (int j=i+1; j<n; j++) {
                int a; cin>>a;
                wei[i][j] = wei[j][i] = abs(a);
                if (a > 0) {
                    adj[i].set(j);
                    adj[j].set(i);
                }
            }
        }

        int res = inf;

        for (int i=0; i<n; i++) {
            for (int j=0; j<n; j++) {
                if (i == j) continue;
                if (adj[i][j]) {
                    // 둘다 안바꿈
                    bs flip;
                    for (int k=0; k<n; k++) {
                        if (k == i || k == j) continue;
                        if (adj[i][k]) flip.set(k);
                    }
                    cnt = w = 0;
                    bs vis;
                    dfs(0, adj, wei, flip, vis);
                    if (cnt == n) {
                        res = min(res, w);
                    }

                    flip.reset();
                    flip.set(i); flip.set(j);
                    // 둘다 바꿈
                    for (int k=0; k<n; k++) {
                        if (k == i || k == j) continue;
                        if (!adj[i][k]) flip.set(k);
                    }
                    cnt = w = 0;
                    vis.reset();
                    dfs(0, adj, wei, flip, vis);
                    if (cnt == n) {
                        res = min(res, w);
                    }
                }
                else {
                    // j만 바꿈
                    bs flip;
                    flip.set(j);
                    for (int k=0; k<n; k++) {
                        if (k == i || k == j) continue;
                        if (adj[i][k]) flip.set(k);
                    }
                    cnt = w = 0;
                    bs vis;
                    dfs(0, adj, wei, flip, vis);
                    if (cnt == n) {
                        res = min(res, w);
                    }

                    // i만 바꿈
                    flip.reset();
                    flip.set(i);
                    for (int k=0; k<n; k++) {
                        if (k == i || k == j) continue;
                        if (!adj[i][k]) flip.set(k);
                    }
                    cnt = w = 0;
                    vis.reset();
                    dfs(0, adj, wei, flip, vis);
                    if (cnt == n) {
                        res = min(res, w);
                    }
                }

            }
        }

        if (res == inf) res = -1;
        cout<<res<<'\n';
    }



    return 0;
}