#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;



struct BCC {
    int n;
    vector<vector<int>> adj;
    vector<int> dfsn;
    vector<vector<pi>> bcc;
    int dcnt = 0;
    vector<pi> stk;

    // 간선의 bcc 번호
    map<pi, int> bccinv;

    vector<int> cut;
    vector<bool> iscut;
    vector<int> deg;

    BCC(int n) : n(n), adj(n), dfsn(n, -1), iscut(n), deg(n) {}

    void addedge(int a, int b) {
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    int dfs(int now, int before) {
        int result = dfsn[now] = dcnt;
        ++dcnt;

        int chd = 0;
        bool flag = false;

        for (auto nxt : adj[now]) {
            if (nxt == before) {
                continue;
            }

            if (dfsn[now] > dfsn[nxt]) {
                stk.emplace_back(min(now, nxt), max(now, nxt));
            }

            if (dfsn[nxt] != -1) {
                result = min(result, dfsn[nxt]);
            }
            else {
                ++chd;
                int tmp = dfs(nxt, now);

                result = min(result, tmp);

                if (tmp >= dfsn[now]) {
                    flag = true;
                    vector<pi> nbcc;

                    while (sz(stk) && stk.back() != pi(min(now, nxt), max(now, nxt))) {
                        nbcc.push_back(stk.back());
                        bccinv[stk.back()] = sz(bcc);
                        stk.pop_back();
                    }
                    nbcc.push_back(stk.back());
                    bccinv[stk.back()] = sz(bcc);
                    stk.pop_back();

                    bcc.push_back(nbcc);
                }
            }



        }

        if (before == -1) {
            if (chd >= 2) {
                cut.push_back(now);
                iscut[now] = true;
            }
        }
        else if (flag) {
            cut.push_back(now);
            iscut[now] = true;
        }


        return result;
    }

    pi solve() {
        for (int i = 0; i < n; i++) {
            if (dfsn[i] == -1) {
                dfs(i, -1);
            }
        }

        if (sz(cut) == 0) {
            return pi(2, n * (n - 1) / 2);
        }

        sort(all(cut));
        cut.erase(unique(all(cut)), cut.end());

        for (auto v : cut) {
            vector<int> u;
            for (auto nxt : adj[v]) {
                int idx = bccinv[pi(min(v, nxt), max(v, nxt))];
                u.push_back(idx);
            }
            sort(all(u));
            u.erase(unique(all(u)), u.end());

            for (auto idx : u) {
                ++deg[idx];
            }
        }

        pi ret = pi(0, 1);

        for (int i = 0; i < sz(bcc); i++) {

            if (deg[i] == 1) {
                ++ret.first;
                vector<int> u;
                for (auto [st, en] : bcc[i]) {
                    if (iscut[st] == false) {
                        u.push_back(st);
                    }

                    if (iscut[en] == false) {
                        u.push_back(en);
                    }
                }

                sort(all(u));
                u.erase(unique(all(u)), u.end());


                ret.second *= sz(u);
            }

        }

        return ret;
    }


};



signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0);



    for (int tc = 1;; tc++) {
        int n; cin >> n;
        if (n == 0) {
            break;
        }
        cout << "Case " << tc << ": ";

        vector<pi> edge(n);

        n = 1;

        for (auto &[i, j] : edge) {
            cin >> i >> j;
            n = max(n, max(i, j));
            --i, --j;
        }

        BCC bcc(n);

        for (auto [i, j] : edge) {
            bcc.addedge(i, j);
        }

        pi ret = bcc.solve();

        cout << ret.first << ' ' << ret.second << '\n';

    }





    return 0;
}