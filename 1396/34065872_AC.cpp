#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;



struct Query {
    int le, ri, x, y, idx;
    bool operator<(const Query &O) {
        return (le + ri) / 2 < (O.le + O.ri) / 2;
    }
};



signed main() {
    ios::sync_with_stdio(0); cin.tie(0);



    int n, m; cin >> n >> m;
    using ti = tuple<int, int, int>;

    vector<ti> edge(m);

    for (auto &[k, i, j] : edge) {
        cin >> i >> j >> k;
    }

    sort(all(edge));

    int Q; cin >> Q;
    vector<Query> query(Q);
    for (int i = 0; i < Q; i++) {
        auto &[le, ri, x, y, idx] = query[i];
        le = 1, ri = 1e6;
        cin >> x >> y;
        idx = i;
    }

    vector<pi> res(Q, pi(-1, -1));


    while (sz(query)) {
        sort(all(query));

        vector<int> par(n + 5, -1);
        vector<int> S(n + 5, 1); // 컴포넌트의 크기

        function<int(int)> Find = [&](int x) {
            return par[x] == -1 ? x : par[x] = Find(par[x]);
        };

        auto Union = [&](int x, int y)->void {
            x = Find(x), y = Find(y);
            if (x != y) {
                par[x] = y;
                S[y] += S[x];
            }
        };

        vector<Query> query_nxt;

        // i : 쿼리 번호, j : 간선 번호
        // 다음 간선의 값이 현재 쿼리 값 이하이면 계속 진행
        for (int i = 0, j = -1; i < sz(query); i++) {
            auto [le, ri, x, y, idx] = query[i];
            int mid = (le + ri) / 2;

            while (j < m - 1) {
                auto [w, u, v] = edge[j + 1];
                if (w <= mid) {
                    ++j;
                    Union(u, v);
                }
                else {
                    break;
                }
            }

            int f = Find(x), g = Find(y);

            if (f == g) {
                res[idx] = pi(mid, S[f]);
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
        if (res[i].first == -1) {
            cout << -1 << '\n';
        }
        else {
            cout << res[i].first << ' ' << res[i].second << '\n';
        }
    }




    return 0;
}