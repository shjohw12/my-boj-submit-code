#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;


signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n, m; cin >> n >> m;
    vector<array<int, 3>> edges(m);

    for (int i = 0; i < m; i++) {
        cin >> edges[i][1] >> edges[i][2] >> edges[i][0];
        --edges[i][1], --edges[i][2];
    }

    sort(all(edges));

    int Q; cin >> Q;

    struct Query {
        int le, ri, x, y, idx;
        bool operator<(Query O) const {
            return le + ri < O.le + O.ri;
        }
    };

    vector<Query> query(Q);
    for (int i = 0; i < Q; i++) {
        cin >> query[i].x >> query[i].y;
        --query[i].x, --query[i].y;
        query[i].le = 0, query[i].ri = m - 1, query[i].idx = i;
    }



    vector<array<int, 2>> res(Q, { -1,-1 });
    vector<Query> query_nxt;

    vector<int> par(n);
    vector<int> com_sz(n);

    function<int(int)> Find = [&](int x) {
        if (par[x] == -1) {
            return x;
        }
        par[x] = Find(par[x]);
        return par[x];
    };


    auto Union = [&](int x, int y)->void {
        x = Find(x), y = Find(y);
        if (x != y) {
            par[x] = y;
            com_sz[y] += com_sz[x];
        }
    };

    // int TEST = 1;

    while (sz(query)) {
        // ++TEST;
        sort(all(query));

        // for (auto [le, ri, x, y, idx] : query) {
        //     cout << le << ' ' << ri << ' ' << x << ' ' << y << ' ' << idx << endl;
        // }

        int edge_idx = -1;

        query_nxt.clear();

        fill(all(par), -1);
        fill(all(com_sz), 1);

        for (auto [le, ri, x, y, idx] : query) {
            int mid = (le + ri) >> 1;

            while (edge_idx < mid) {
                ++edge_idx;

                auto [_, u, v] = edges[edge_idx];

                Union(u, v);
            }

            int fx = Find(x), fy = Find(y);

            if (fx == fy) {
                res[idx] = { edges[mid][0], com_sz[fx] };
                ri = mid - 1;
            }
            else {
                le = mid + 1;
            }

            if (le <= ri) {
                query_nxt.push_back({ le,ri,x,y,idx });
            }
        }

        swap(query, query_nxt);
    }



    for (int i = 0; i < Q; i++) {
        if (res[i][0] == -1) {
            cout << -1 << '\n';
        }
        else {
            cout << res[i][0] << ' ' << res[i][1] << '\n';
        }
    }








    return 0;
}