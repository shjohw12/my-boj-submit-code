#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;







signed main() {
    ios::sync_with_stdio(0); cin.tie(0);


    while (1) {
        int n; cin >> n;
        if (n == 0) {
            break;
        }

        vector<string> a(n);

        vector<string> line(n);
        cin >> ws;
        for (int i = 0; i < n; i++) {
            getline(cin, line[i]);
            stringstream ss(line[i]);
            string s; ss >> s;
            a[i] = s;
        }

        sort(all(a));

        vector<vector<int>> adj(n);
        vector<vector<int>> rev(n);

        auto addedge = [&](int st, int en) {
            adj[st].push_back(en);
            rev[en].push_back(st);
        };

        for (int i = 0; i < n; i++) {
            stringstream ss(line[i]);

            string s; ss >> s;

            int cur = lower_bound(all(a), s) - a.begin();

            while (ss >> s) {
                int nxt = lower_bound(all(a), s) - a.begin();
                addedge(nxt, cur);
            }
        }

        vector<bool> vis(n);
        vector<int> post;

        function<void(int)> getpost = [&](int cur) {
            vis[cur] = true;

            for (auto nxt : rev[cur]) {
                if (!vis[nxt]) {
                    getpost(nxt);
                }
            }

            post.push_back(cur);
        };

        int sccnum = 0;
        vector<int> sccinv(n);
        vector<vector<int>> scc(n + 5);

        function<void(int)> getscc = [&](int cur) {
            vis[cur] = false;
            scc[sccnum].push_back(cur);
            sccinv[cur] = sccnum;

            for (auto nxt : adj[cur]) {
                if (vis[nxt]) {
                    getscc(nxt);
                }
            }
        };

        for (int i = 0; i < n; i++) {
            if (!vis[i]) {
                getpost(i);
            }
        }

        reverse(all(post));

        for (auto i : post) {
            if (vis[i]) {
                ++sccnum;
                getscc(i);
            }
        }

        vector<bool> dp(sccnum + 5);

        vector<string> res;

        for (int i = 1; i <= sccnum; i++) {



            if (sz(scc[i]) >= 2) {
                dp[i] = true;
            }
            else {
                for (auto j : scc[i]) {
                    for (auto nxt : adj[j]) {
                        if (dp[sccinv[nxt]]) {
                            dp[i] = true;
                            break;
                        }
                    }
                    if (dp[i]) {
                        break;
                    }
                }
            }

            if (dp[i]) {
                for (auto j : scc[i]) {
                    res.push_back(a[j]);
                }
            }
        }

        sort(all(res));

        cout << sz(res) << '\n';
        for (auto &i : res) {
            cout << i << ' ';
        }
        cout << '\n';
















    }







    return 0;
}