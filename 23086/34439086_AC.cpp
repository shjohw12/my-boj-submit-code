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



    int n, m, K; cin >> n >> m >> K;

    vector<pi> edge(m);
    for (auto &[i, j] : edge) {
        cin >> i >> j;
        --i, --j;
    }

    vector<int> cut(K);
    for (auto &i : cut) {
        cin >> i;
        --i;
    }


    int here = -1;
    int small, big;

    for (int le = 0, ri = K; le <= ri;) {
        int mid = (le + ri) / 2;

        vector<bool> chk(m);

        for (int i = 0; i < mid; i++) {
            chk[cut[i]] = true;
        }

        vector<vector<int>> adj(n);

        for (int i = 0; i < m; i++) {
            if (chk[i]) {
                continue;
            }

            auto [a, b] = edge[i];
            adj[a].push_back(b);
            adj[b].push_back(a);
        }

        vector<int> type(n, -1);

        function<bool(int)> dfs = [&](int cur) {
            for (auto nxt : adj[cur]) {
                if (type[nxt] != -1) {
                    if (type[cur] == type[nxt]) {
                        return false;
                    }
                }
                else {
                    type[nxt] = type[cur] ^ 1;
                    bool ret = dfs(nxt);
                    if (ret == false) {
                        return false;
                    }
                }
            }
            return true;
        };

        type[0] = 0;

        if (dfs(0)) {
            here = mid;
            ri = mid - 1;
            int t0 = 0, t1 = 0;
            for (int i = 0; i < n; i++) {
                if (type[i] == 0) {
                    ++t0;
                }
                else {
                    ++t1;
                }
            }
            if (t0 > t1) {
                swap(t0, t1);
            }
            small = t0, big = t1;
        }
        else {
            le = mid + 1;
        }

    }


    if (here == -1) {
        cout << -1 << '\n';
    }
    else {
        cout << here << '\n';
        cout << small << ' ' << big << '\n';
    }



    return 0;
}