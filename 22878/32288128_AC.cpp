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
    vector<int> A;
    int node_size, base;

    Segtree(int st, int en) : node_size(en - st + 1), base(st), A((en - st + 1) * 2 + 5) {}

    // Segtree(int st, int en, auto origin) : node_size(en - st + 1), base(st), A((en - st + 1) * 2 + 5) {
    //     for (int i = node_size, j = st; j <= en; i++, j++) {
    //         A[i] = origin[j];
    //     }

    //     for (int i = node_size - 1; i; i--) {
    //         A[i] = A[i << 1] + A[i << 1 | 1];
    //     }

    //     // for (int i = node_size - 1; i; i--) {
    //     //     A[i] = min(A[i << 1], A[i << 1 | 1]);
    //     // }

    //     // for (int i = node_size - 1; i; i--) {
    //     //     A[i] = max(A[i << 1], A[i << 1 | 1]);
    //     // }
    // }

    // sum query
    int solve(int le, int ri) {
        int ret = 0;
        for (le += node_size - base, ri += node_size - base; le <= ri; le >>= 1, ri >>= 1) {
            if (le & 1) ret += A[le++];
            if (~ri & 1) ret += A[ri--];
        }
        return ret;
    }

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
    // int solve(int le, int ri) {
    //     int ret = minf;
    //     for (le += node_size - base, ri += node_size - base; le <= ri; le >>= 1, ri >>= 1) {
    //         if (le & 1) ret = max(ret, A[le++]);
    //         if (~ri & 1) ret = max(ret, A[ri--]);
    //     }
    //     return ret;
    // }

    void update(int idx, int val) {
        A[idx += node_size - base] += val;

        for (idx >>= 1; idx; idx >>= 1) {
            A[idx] = A[idx << 1] + A[idx << 1 | 1];

            // A[idx] = min(A[idx << 1], A[idx << 1 | 1]);

            // A[idx] = max(A[idx << 1], A[idx << 1 | 1]);
        }
    }
};


signed main() {
    ios::sync_with_stdio(0); cin.tie(0);


    int n; cin >> n;
    vector<int> p(n), q(n), x(n), y(n);

    for (auto &i : p) cin >> i;
    for (auto &i : q) cin >> i;
    using ti = tuple<int, int, int>;
    vector<ti> u, v;


    Segtree psum(-1e6, 1e6);
    Segtree pcnt(-1e6, 1e6);
    Segtree qsum(-1e6, 1e6);
    Segtree qcnt(-1e6, 1e6);

    for (int i = 0; i < n; i++) {
        x[i] = p[i] - q[i];
        y[i] = p[i] + q[i];
        u.push_back(ti(y[i], x[i], p[i]));
        psum.update(x[i], p[i]);
        pcnt.update(x[i], 1);
        v.push_back(ti(y[i], x[i], q[i]));
        qsum.update(x[i], q[i]);
        qcnt.update(x[i], 1);
    }

    sort(all(u));
    sort(all(v));

    sort(all(p));
    sort(all(q));

    int res = 0;

    for (int i = 0; i < n; i++) {
        res += (n - 1 - i) * -p[i] + i * p[i];
        res += (n - 1 - i) * -q[i] + i * q[i];
    }

    for (int i = 0; i < n; i++) {
        auto [_, xx, pp] = u[i];
        int mx = psum.solve(xx, 1e6) - pp * pcnt.solve(xx, 1e6);
        psum.update(xx, -pp);
        pcnt.update(xx, -1);

        int qq;
        tie(_, xx, qq) = v[i];
        mx += qsum.solve(-1e6, xx - 1) - qq * qcnt.solve(-1e6, xx - 1);
        res -= mx;
        qsum.update(xx, -qq);
        qcnt.update(xx, -1);
    }

    cout << res * 2 << '\n';

    return 0;
}