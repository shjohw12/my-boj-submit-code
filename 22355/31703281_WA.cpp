#include<bits/stdc++.h>
// #define int ll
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

    Segtree(int st, int en) : node_size(en - st + 1), base(st), A((en - st + 1 + 5) << 1) {}

    // Segtree(int st, int en, auto origin) : node_size(en - st + 1), base(st), A((en - st + 1 + 5) << 1) {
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

    void clear() {
        fill(all(A), 0);
    }

    int sumq(int le, int ri) {
        int ret = 0;
        for (le += node_size - base, ri += node_size - base; le <= ri; le >>= 1, ri >>= 1) {
            if (le & 1) ret += A[le++];
            if (~ri & 1) ret += A[ri--];
        }
        return ret;
    }

    // int minq(int le, int ri) {
    //     int ret = inf;
    //     for (le += node_size - base, ri += node_size - base; le <= ri; le >>= 1, ri >>= 1) {
    //         if (le & 1) ret = min(ret, A[le++]);
    //         if (~ri & 1) ret = min(ret, A[ri--]);
    //     }
    //     return ret;
    // }

    // int maxq(int le, int ri) {
    //     int ret = minf;
    //     for (le += node_size - base, ri += node_size - base; le <= ri; le >>= 1, ri >>= 1) {
    //         if (le & 1) ret = max(ret, A[le++]);
    //         if (~ri & 1) ret = max(ret, A[ri--]);
    //     }
    //     return ret;
    // }

    void update(int idx, int val) {
        A[idx += node_size - base] = val;

        // A[idx += node_size - base] += val;

        for (idx >>= 1; idx; idx >>= 1) {
            A[idx] = A[idx << 1] + A[idx << 1 | 1];

            // A[idx] = min(A[idx << 1], A[idx << 1 | 1]);

            // A[idx] = max(A[idx << 1], A[idx << 1 | 1]);
        }
    }
};


signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n, K; cin >> n >> K;
    vector<int> H(n + 5);

    vector<pi> zip;

    for (int i = 1; i <= n; i++) {
        cin >> H[i];
        zip.push_back(pi(H[i], i));
    }

    vector<int> A(n + 5), B(n + 5);

    for (int i = 1; i <= n; i++) cin >> A[i];
    for (int i = 1; i <= n; i++) cin >> B[i];

    sort(all(zip));

    int res = inf;

    // a합세그
    Segtree T1(0, sz(zip) - 1);
    // b합세그
    Segtree T2(0, sz(zip) - 1);
    // aH합세그
    Segtree T3(0, sz(zip) - 1);
    // bH합세그
    Segtree T4(0, sz(zip) - 1);

    auto f = [&](int idx, int h) {
        int ret = T1.sumq(0, idx - 1) * h;
        ret -= T3.sumq(0, idx - 1);
        ret -= T2.sumq(idx, sz(zip) - 1) * h;
        ret += T4.sumq(idx, sz(zip) - 1);
        return ret;
    };

    for (int lp = 1, rp = 0; rp < n;) {
        while (rp - lp + 1 < K) {
            ++rp;
            int x = lower_bound(all(zip), pi(H[rp], rp)) - zip.begin();
            T1.update(x, A[rp]);
            T2.update(x, B[rp]);
            T3.update(x, A[rp] * H[rp]);
            T4.update(x, B[rp] * H[rp]);
        }

        int lo = 1, hi = 100000;

        while (hi - lo > 3) {
            int le = (lo + lo + hi) / 3;
            int ri = (lo + hi + hi) / 3;

            int lidx = lower_bound(all(zip), pi(le, inf)) - zip.begin();
            int ridx = lower_bound(all(zip), pi(ri, inf)) - zip.begin();

            if (f(lidx, le) > f(ridx, ri)) {
                lo = le;
            }
            else {
                hi = ri;
            }
        }

        for (int i = lo; i <= hi; i++) {
            int idx = lower_bound(all(zip), pi(i, inf)) - zip.begin();
            res = min(res, f(idx, i));
        }

        int x = lower_bound(all(zip), pi(H[lp], lp)) - zip.begin();
        T1.update(x, 0);
        T2.update(x, 0);
        T3.update(x, 0);
        T4.update(x, 0);
        ++lp;
    }

    cout << res << '\n';


    return 0;
}