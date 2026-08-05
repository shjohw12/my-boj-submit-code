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


        vector<vector<int>> off(3);
        vector<int> inv(n);
        int cnt = 0;


        function<void(int,int)> dfs = [&](int cur, int p) {
            low[cur] = in[cur] = ++num;
            off[cnt].push_back(cur);
            inv[cur] = cnt;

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

        bool ok = 1;

        for (int i=0; i<n; i++) {
            if (!in[i]) {
                if (cnt == 3) {
                    ok = 0;
                    break;
                }
                dfs(i, -1);
                ++cnt;
            }
        }

        if (ok == 0) {
            if (res == inf) res = -1;
            cout<<res<<'\n';
            continue;
        }

        for (auto [pa, w] : bridge) {
            assert(in[pa.second] == in[pa.first] + 1);

            int k = in[pa.first];

            auto iin = in;

            if (cnt == 3) {
                bool flag = 0;
                for (int i=0; i<3; i++) {
                    if (i == inv[pa.first]) continue;
                    for (auto j : off[i]) {
                        if (flag == 0) {
                            iin[j] = minf;
                            flag = 1;
                        }
                        else {
                            iin[j] = inf;
                        }
                    }
                }
            }
            else if (cnt == 2) {
                for (int i=0; i<2; i++) {
                    if (i == inv[pa.first]) continue;
                    for (auto j : off[i]) {
                        iin[j] = minf;
                    }
                }
            }

            for (int tt=2; tt; tt--) {
                int tmp = w;
                int chk = n-2;

                fill(all(par), -1);
                for (auto [pa2, w2] : red) {
                    auto [a,b] = pa2;

                    auto [aa,bb] = pi(iin[a], iin[b]);
                    if (aa > bb) swap(aa, bb);
                    if (aa <= k && bb > k) continue;

                    a = Find(a), b = Find(b);
                    if (a == b) {
                        tmp = inf;
                        break;
                    }
                    tmp += w2;
                    --chk;
                }

                if (chk == 0) {
                    res = min(res, tmp);
                }

                if (cnt == 1 || tt == 1) break;

                if (cnt == 3) {
                    bool flag = 0;
                    for (int i=0; i<3; i++) {
                        if (i == inv[pa.first]) continue;
                        for (auto j : off[i]) {
                            if (flag == 0) {
                                iin[j] = inf;
                                flag = 1;
                            }
                            else {
                                iin[j] = minf;
                            }
                        }
                    }
                }
                else {
                    for (int i=0; i<2; i++) {
                        if (i == inv[pa.first]) continue;
                        for (auto j : off[i]) {
                            iin[j] = inf;
                        }
                    }
                }
            }
        }

        if (res == inf) res = -1;

        cout<<res<<'\n';
    }


    return 0;
}