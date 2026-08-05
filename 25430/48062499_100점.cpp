#include<bits/stdc++.h>
using namespace std;

const long long inf = 1e18;

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

#ifdef LOCAL
    freopen("output.txt", "w", stdout);
    freopen("debug.txt", "w", stderr);
#endif

    int n, m; cin >> n >> m;

    vector<array<int, 3>> edges(m);
    for (int i = 0; i < m; i++) {
        cin >> edges[i][1] >> edges[i][2] >> edges[i][0];
    }

#define all(x) (x).begin(),(x).end()

    sort(all(edges));

    vector<long long> dist(n + 1, inf);

    int S, T; cin >> S >> T;

    dist[S] = 0;

    for (int i = 0; i < m;) {

        // for (auto x : dist) {
        //     cerr << x << ' ';
        // }
        // cerr << endl;

        int j = i;

        while (j + 1 < m && edges[j + 1][0] == edges[i][0]) {
            ++j;
        }

        vector<pair<int, long long>> v;

        for (int it = i; it <= j; it++) {
            auto [w, st, en] = edges[it];

            if (dist[st] + w < dist[en]) {
                v.emplace_back(en, dist[st] + w);
            }
            if (dist[en] + w < dist[st]) {
                v.emplace_back(st, dist[en] + w);
            }
        }

        for (auto [vtx, d] : v) {
            dist[vtx] = min(dist[vtx], d);
        }



        i = j + 1;
    }


    if (dist[T] == inf) {
        cout << "DIGESTA" << '\n';
    }
    else {
        cout << dist[T] << '\n';
    }


    return 0;
}