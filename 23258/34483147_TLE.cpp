#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;



vector<pi> aadj[305];
int dist[305][305][305];



signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n, Q; cin >> n >> Q;
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            int a; cin >> a;
            if (a > 0) {
                aadj[i].push_back(pi(a, j));
            }
        }
    }

    memset(dist, 0x3f, sizeof(dist));

    for (int i = 1; i <= n; i++) {
        dist[0][i][i] = 0;
    }

    auto dijk = [&](int x, int st, vector<vector<pi>> &adj) {
        dist[x][st][st] = 0;
        priority_queue<pi, vector<pi>, greater<pi>> pq;
        pq.emplace(0, st);

        while (sz(pq)) {
            auto [curd, cur] = pq.top(); pq.pop();
            if (dist[x][st][cur] != curd) {
                continue;
            }
            for (auto [nxtd, nxt] : adj[cur]) {
                if (dist[x][st][nxt] > curd + nxtd) {
                    dist[x][st][nxt] = curd + nxtd;
                    pq.emplace(curd + nxtd, nxt);
                }
            }
        }
    };

    vector<vector<pi>> adj(n + 5);

    for (int x = 1; x <= n; x++) {

        for (auto [d, nxt] : aadj[x]) {
            adj[nxt].emplace_back(d, x);
        }

        for (int i = 1; i <= n; i++) {
            dijk(x, i, adj);
        }
    }


    while (Q--) {
        int C, st, en; cin >> C >> st >> en;

        int res = inf;

        for (int i = 1; i <= n; i++) {
            res = min(res, dist[C - 1][st][i] + dist[C - 1][en][i]);
        }

        if (res == inf) {
            res = -1;
        }

        cout << res << '\n';

    }







    return 0;
}