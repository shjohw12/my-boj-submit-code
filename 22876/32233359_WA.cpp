#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;


struct Segtree {
    struct Node {
        int mx, smx;
    };

    vector<Node> A;
    int node_size, base;

    // Segtree(int st, int en) : node_size(en - st + 1), base(st), A((en - st + 1 + 5) << 1) {}

    Segtree(int st, int en, auto origin) : node_size(en - st + 1), base(st), A((en - st + 1 + 5) << 1) {
        for (int i = node_size, j = st; j <= en; i++, j++) {
            A[i] = { origin[j], 0 };
        }

        for (int i = node_size - 1; i; i--) {
            vector<int> t = { A[i << 1].mx, A[i << 1].smx, A[i << 1 | 1].mx, A[i << 1 | 1].smx };
            sort(all(t), greater<int>());
            A[i] = { t[0],t[1] };
        }

        // for (int i = node_size - 1; i; i--) {
        //     A[i] = min(A[i << 1], A[i << 1 | 1]);
        // }

        // for (int i = node_size - 1; i; i--) {
        //     A[i] = max(A[i << 1], A[i << 1 | 1]);
        // }
    }

    // sum query
    // int solve(int le, int ri) {
    //     int ret = 0;
    //     for (le += node_size - base, ri += node_size - base; le <= ri; le >>= 1, ri >>= 1) {
    //         if (le & 1) ret += A[le++];
    //         if (~ri & 1) ret += A[ri--];
    //     }
    //     return ret;
    // }

    // min query
    // int solve(int le, int ri) {
        // int ret = inf;
        // for (le += node_size - base, ri += node_size - base; le <= ri; le >>= 1, ri >>= 1) {
            // if (le & 1) ret = min(ret, A[le++]);
            // if (~ri & 1) ret = min(ret, A[ri--]);
        // }
        // return ret;
    // }

    // max query
    int solve(int le, int ri) {
        Node ret = { 0,0 };

        for (le += node_size - base, ri += node_size - base; le <= ri; le >>= 1, ri >>= 1) {
            if (le & 1) {
                vector<int> t = { ret.mx, ret.smx, A[le].mx, A[le].smx };
                sort(all(t), greater<int>());
                ret = { t[0],t[1] };
                ++le;
            }
            if (~ri & 1) {
                vector<int> t = { ret.mx, ret.smx, A[ri].mx, A[ri].smx };
                sort(all(t), greater<int>());
                ret = { t[0],t[1] };
                --ri;
            }
        }

        return ret.mx + ret.smx;
    }

    void update(int idx, int val) {
        A[idx += node_size - base].mx += val;

        // A[idx += node_size - base] += val;

        for (idx >>= 1; idx; idx >>= 1) {
            vector<int> t = { A[idx << 1].mx, A[idx << 1].smx, A[idx << 1 | 1].mx, A[idx << 1 | 1].smx };
            sort(all(t), greater<int>());
            A[idx] = { t[0],t[1] };
        }
    }
};


signed main() {
    ios::sync_with_stdio(0); cin.tie(0);


    int n; cin >> n;

    vector<int> gasum(1001001), sesum(1001001);
    vector<vector<pi>> ga(1001001), se(1001001);

    set<pi> s;

    for (int i = 1; i <= n; i++) {
        int x, y, v; cin >> x >> y >> v;
        assert(s.count(pi(x, y)) == 0);
        s.insert(pi(x, y));
        ga[y].push_back(pi(x, v));
        se[x].push_back(pi(y, v));
        gasum[y] += v;
        sesum[x] += v;
    }

    Segtree gatree(1, 1000000, gasum.begin());
    Segtree setree(1, 1000000, sesum.begin());

    int res = 0;

    // 가로로 먼저 검격날려서 세로 방향의 세그트리 변화를 살피자
    for (int i = 1; i <= 1000000; i++) {
        int cur = gasum[i];
        for (auto [x, v] : ga[i]) {
            setree.update(x, -v);
        }

        res = max(res, cur + setree.solve(1, 1000000));

        for (auto [x, v] : ga[i]) {
            setree.update(x, v);
        }
    }

    // 세로로 먼저 검격날려서 가로 방향의 세그트리 변화를 살피자
    for (int i = 1; i <= 1000000; i++) {
        int cur = sesum[i];
        for (auto [y, v] : se[i]) {
            gatree.update(y, -v);
        }

        res = max(res, cur + gatree.solve(1, 1000000));
        for (auto [y, v] : se[i]) {
            gatree.update(y, v);
        }
    }

    sort(all(gasum), greater<int>());
    sort(all(sesum), greater<int>());

    res = max({ res,gasum[0] + gasum[1] + gasum[2], sesum[0] + sesum[1] + sesum[2] });


    cout << res << '\n';


    return 0;
}