#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;



vector<pi> adj[305];
int dist[305][305];



signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n, Q; cin >> n >> Q;

    memset(dist, 0x3f, sizeof(dist));
    for (int i = 1; i <= n; i++) {
        dist[i][i] = 0;
    }

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            int a; cin >> a;
            if (a > 0) {
                adj[i].emplace_back(a, j);
            }
        }
    }

    using qi = tuple<int, int, int, int>;
    vector<qi> query(Q);

    for (int i = 0; i < Q; i++) {
        auto &[C, st, en, idx] = query[i];
        cin >> C >> st >> en;
        idx = i;
    }

    sort(all(query));

    vector<int> res(Q, inf);

    for (int k = 1, q = 0;; k++) {

        while (q < Q) {
            auto [C, st, en, idx] = query[q];
            if (C == k) {
                res[idx] = min(dist[st][en], dist[en][st]);
                for (int i = 1; i <= k; i++) {
                    res[idx] = min(res[idx], dist[st][i] + dist[en][i]);
                }
                if (res[idx] == inf) {
                    res[idx] = -1;
                }
                ++q;
            }
            else {
                break;
            }
        }

        if (q == Q) {
            break;
        }

        for (auto [d, nxt] : adj[k]) {
            dist[nxt][k] = min(dist[nxt][k], d);
            if (nxt <= k) {
                dist[k][nxt] = min(dist[k][nxt], d);
            }
        }

        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= n; j++) {
                dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j]);
            }
        }

    }




    for (int i = 0; i < Q; i++) {
        cout << res[i] << '\n';
    }





    return 0;
}