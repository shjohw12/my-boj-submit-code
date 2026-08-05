#include<bits/stdc++.h>
using namespace std;
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;





signed main() {
    ios::sync_with_stdio(0); cin.tie(0);


    while (1) {
        int n,M; cin>>n>>M;
        if (n == 0) break;

        vector<vector<int>> adj(n);

        while (M--) {
            int a,b; cin>>a>>b;
            adj[a].push_back(b);
            adj[b].push_back(a);
        }

        vector<bool> vis(1<<n);
        vector<pi> par(1<<n);

        queue<int> que;
        que.push((1<<n)-1);
        vis[(1<<n)-1] = 1;

        vector<int> res;

        while (sz(que)) {
            int cur = que.front(); que.pop();

            for (int i=0; i<n; i++) {
                if (cur & (1<<i)) {
                    // i에 쏜 경우
                    int nxt = 0;
                    for (int j=0; j<n; j++) {
                        if (i == j) continue;
                        if (cur & (1<<j)) {
                            for (auto k : adj[j]) {
                                nxt |= 1<<k;
                            }
                        }
                    }

                    if (nxt == 0) {
                        res.push_back(i);
                        for (int j=cur; j!=(1<<n)-1; j=par[j].second) {
                            res.push_back(par[j].first);
                        }
                        reverse(all(res));
                        break;
                    }

                    if (vis[nxt]) continue;

                    que.push(nxt);
                    vis[nxt] = 1;
                    par[nxt] = pi(i, cur);
                }
            }

            if (sz(res)) break;
        }

        if (sz(res) == 0) cout<<"Impossible"<<'\n';
        else {
            cout<<sz(res)<<": ";
            for (auto i : res) cout<<i<<' ';
            cout<<'\n';
        }

    }


    return 0;
}