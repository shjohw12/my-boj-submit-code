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



    int n, Q; cin >> n >> Q;

    // 간선의 라이프 타임을 저장하는 map
    map<pi, vector<pi>> life;

    // 3번 쿼리 개수
    int q = 0;

    vector<pi> query;

    while (Q--) {
        int t, a, b; cin >> t >> a >> b;
        if (a > b) {
            swap(a, b);
        }
        // 추가
        if (t == 1) {
            // q + 1 번째 3번 쿼리부터는 살아있게 된다
            life[pi(a, b)].push_back(pi(q + 1, -1));
        }
        // 제거
        else if (t == 2) {
            // 마지막으로 추가한 a-b 간선은 q 번째 3번 쿼리까지 살아있게 된다
            life[pi(a, b)].back().second = q;
        }
        else if (t == 3) {
            query.push_back(pi(a, b));
            ++q;
        }
    }


    vector<vector<pi>> node(4 * q + 5);


    // 구간에 살아있는 간선 추가(최대 log번)
    function<void(int, int, int, int, int, pi)> add = [&](int nidx, int st, int en, int le, int ri, pi edge) {
        if (st > ri || en < le || le > ri || st > en) {
            return;
        }

        if (le <= st && en <= ri) {
            node[nidx].push_back(edge);
            return;
        }

        add(nidx * 2, st, (st + en) / 2, le, ri, edge);
        add(nidx * 2 + 1, (st + en) / 2 + 1, en, le, ri, edge);
    };

    for (auto &[edge, v] : life) {
        // 끝까지 살아있는 간선 처리
        if (v.back().second == -1) {
            v.back().second = q;
        }
        // 구간에 살아있는 간선 추가
        for (auto seg : v) {
            add(1, 1, q, seg.first, seg.second, edge);
        }
    }



    vector<int> par(n + 5, -1);
    vector<int> rnk(n + 5);
    // 연결한 간선 관리하는 스택
    vector<pi> stk;

    function<int(int)> Find = [&](int x) {
        while (par[x] != -1) {
            x = par[x];
        }
        return x;
    };

    auto Union = [&](int x, int y)->bool {
        x = Find(x), y = Find(y);
        if (x == y) {
            return false;
        }
        if (rnk[x] > rnk[y]) {
            swap(x, y);
        }
        par[x] = y;
        if (rnk[x] == rnk[y]) {
            ++rnk[y];
            // y의 rnk가 증가한 것을 표시
            stk.emplace_back(x, -y);
        }
        else {
            stk.emplace_back(x, y);
        }
        return true;
    };

    // 연결한 간선 분리
    auto rollback = [&]()->void {
        auto [x, y] = stk.back(); stk.pop_back();
        par[x] = -1;
        if (y < 0) {
            --rnk[-y];
        }
    };



    function<void(int, int, int)> solve = [&](int nidx, int st, int en) {
        int cnt = 0;
        for (auto edge : node[nidx]) {
            cnt += Union(edge.first, edge.second);
            // cout << edge.first << ' ' << edge.second << endl;
        }
        if (st == en) {
            auto [x, y] = query[st - 1];

            cout << (Find(x) == Find(y)) << '\n';
            while (cnt--) {
                rollback();
            }
            return;
        }

        solve(nidx * 2, st, (st + en) / 2);
        solve(nidx * 2 + 1, (st + en) / 2 + 1, en);
        while (cnt--) {
            rollback();
        }
    };

    solve(1, 1, q);






    return 0;
}