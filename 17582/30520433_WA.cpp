#include<bits/stdc++.h>
// #define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;





signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    using P = pair<pi,int>;

    int n;
    while (1) {
        cin>>n;
        if (n == 0) break;

        if (n == 2) {
            cin>>n;
            cout<<abs(n)<<'\n';
            continue;
        }

        vector<P> red;
        vector<vector<pi>> adj(n);

        for (int i=0; i<n; i++) {
            for (int j=i+1; j<n; j++) {
                int a; cin>>a;
                if (a > 0) {
                    red.push_back(P(pi(i,j), a));
                }
                else {
                    adj[i].push_back(pi(-a, j));
                    adj[j].push_back(pi(-a, i));
                }
            }
        }

        vector<int> par(n);

        function<int(int)> Find = [&](int x) {
            return par[x] == -1 ? x : par[x] = Find(par[x]);
        };

        int res = inf;

        if (sz(red) == n-1) {
            fill(all(par), -1);
            int tmp = 0;
            for (auto [i,j] : red) {
                i.first = Find(i.first), i.second = Find(i.second);
                if (i.first == i.second) {
                    tmp = inf;
                    break;
                }
                tmp += j;
            }
            res = min(res, tmp);
        }


        vector<int> in(n), low(n);
        int num = 0;
        vector<P> bridge;


        function<void(int,int)> dfs = [&](int cur, int p) {
            low[cur] = in[cur] = ++num;

            for (auto [w,nxt] : adj[cur]) {
                if (nxt == p || in[cur] < in[nxt]) continue;

                if (!in[nxt]) {
                    dfs(nxt, cur);
                    low[cur] = min(low[cur], low[nxt]);


                    if (in[cur] < low[nxt]) {
                        bridge.push_back(P(pi(cur,nxt), w));
                    }
                }
                else {
                    low[cur] = min(low[cur], in[nxt]);
                }
            }
        };

        for (int i=0; i<n; i++) {
            if (!in[i] && sz(adj[i])) dfs(i, -1);
        }

        vector<int> off;

        for (int i=0; i<n; i++) {
            if (!in[i]) {
                off.push_back(i);
                if (sz(off) >= 3) break;
            }
        }

        if (sz(off) >= 3) {
            cout<<-1<<'\n';
            continue;
        }

        for (auto [pa, w] : bridge) {
            int k = in[pa.first];

            if (sz(off) >= 1) in[off[0]] = minf;
            if (sz(off) == 2) {
                in[off[1]] = inf;
            }


            for (int tt=4; tt; tt--) {
                int tmp = w;
                int cnt = n-2;

                fill(all(par), -1);
                for (auto [pa2, w2] : red) {
                    auto [a,b] = pa2;

                    auto [aa,bb] = pi(in[a], in[b]);
                    if (aa > bb) swap(aa, bb);
                    if (aa <= k && bb > k) continue;

                    a = Find(a), b = Find(b);
                    if (a == b) {
                        tmp = inf;
                        break;
                    }
                    tmp += w2;
                    --cnt;
                }

                if (cnt == 0) {
                    res = min(res, tmp);
                }

                if (sz(off) == 0) break;
                if (sz(off) == 1) {
                    if (tt == 4) {
                        in[off[0]] = inf;
                    }
                    else break;
                }
                else {
                    if (tt == 4) {
                        swap(in[off[0]], in[off[1]]);
                    }
                    else if (tt == 3) {
                        in[off[0]] = in[off[1]] = inf;
                    }
                    else if (tt == 2) {
                        in[off[0]] = in[off[1]] = minf;
                    }
                }
            }
        }

        if (res == inf) res = -1;

        cout<<res<<'\n';
    }


    return 0;
}