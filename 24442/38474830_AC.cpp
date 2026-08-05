#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;


struct Node {
    pi val;
    int lazy;
    Node(pi val = pi(0, 0), int lazy = 0) : val(val), lazy(lazy) {}
};

struct Segtree {
    vector<Node> A;

    Segtree(int node_size) : A(node_size * 4 + 5, Node(pi(minf, minf), 0)) {}

    // Segtree(int st, int en, auto origin) : A((en - st + 1) * 4 + 5) {
    //     init(1, st, en, origin);
    // }

    // void init(int nidx, int st, int en, auto origin) {
    //     if (st == en) {
    //         A[nidx].val = origin[st];
    //         return;
    //     }
    //     init(nidx << 1, st, (st + en) >> 1, origin);
    //     init(nidx << 1 | 1, ((st + en) >> 1) + 1, en, origin);

    //     A[nidx].val = A[nidx << 1].val + A[nidx << 1 | 1].val;

    //     // A[nidx].val = min(A[nidx << 1].val, A[nidx << 1 | 1].val);

    //     // A[nidx].val = max(A[nidx << 1].val, A[nidx << 1 | 1].val);
    // }

    void prop(int nidx, int st, int en) {
        if (A[nidx].lazy == 0) {
            return;
        }
        A[nidx].val.first += A[nidx].lazy;

        // A[nidx].val = A[nidx].lazy;

        if (st != en) {
            A[nidx << 1].lazy += A[nidx].lazy;
            A[nidx << 1 | 1].lazy += A[nidx].lazy;
        }
        A[nidx].lazy = 0;
    }

    // int solve(int nidx, int st, int en, int le, int ri) {
    //     prop(nidx, st, en);
    //     if (st > ri || en < le || le > ri) {
    //         return 0;
    //     }
    //     if (le <= st && en <= ri) {
    //         return A[nidx].val;
    //     }
    //     return solve(nidx << 1, st, (st + en) >> 1, le, ri) + solve(nidx << 1 | 1, ((st + en) >> 1) + 1, en, le, ri);
    // }

    // int solve(int nidx, int st, int en, int le, int ri) {
    //     prop(nidx, st, en);
    //     if (st > ri || en < le || le > ri) {
    //         return inf;
    //     }
    //     if (le <= st && en <= ri) {
    //         return A[nidx].val;
    //     }
    //     return min(solve(nidx << 1, st, (st + en) >> 1, le, ri), solve(nidx << 1 | 1, ((st + en) >> 1) + 1, en, le, ri));
    // }

    pi solve(int nidx, int st, int en, int le, int ri) {
        prop(nidx, st, en);
        if (st > ri || en < le || le > ri) {
            return pi(minf, minf);
        }
        if (le <= st && en <= ri) {
            return A[nidx].val;
        }
        return max(solve(nidx << 1, st, (st + en) >> 1, le, ri), solve(nidx << 1 | 1, ((st + en) >> 1) + 1, en, le, ri));
    }

    void update(int nidx, int st, int en, int le, int ri, int val) {
        prop(nidx, st, en);
        if (st > ri || en < le || le > ri) {
            return;
        }
        if (le <= st && en <= ri) {
            A[nidx].val.first += val;

            // A[nidx].val = val;

            if (st != en) {
                A[nidx << 1].lazy += val;
                A[nidx << 1 | 1].lazy += val;
            }
            return;
        }
        update(nidx << 1, st, (st + en) >> 1, le, ri, val);
        update(nidx << 1 | 1, ((st + en) >> 1) + 1, en, le, ri, val);
        A[nidx].val = max(A[nidx << 1].val, A[nidx << 1 | 1].val);
    }

    void update2(int nidx, int st, int en, int idx, pi val) {
        prop(nidx, st, en);
        if (st == en) {
            A[nidx].val = val;
            return;
        }

        if (idx <= ((st + en) >> 1)) {
            update2(nidx << 1, st, (st + en) >> 1, idx, val);
        }
        else {
            update2(nidx << 1 | 1, ((st + en) >> 1) + 1, en, idx, val);
        }
        A[nidx].val = max(A[nidx << 1].val, A[nidx << 1 | 1].val);
    }

    // find idx with k-th element
    // int find_kth(int nidx, int st, int en, int k) {
    //     prop(nidx, st, en);
    //     if (k <= 0 || A[nidx].val < k) {
    //         return -1;
    //     }
    //     if (st == en) {
    //         return st;
    //     }
    //     prop(nidx << 1, st, (st + en) >> 1);
    //     if (A[nidx << 1].val >= k) {
    //         return find_kth(nidx << 1, st, (st + en) >> 1, k);
    //     }
    //     return find_kth(nidx << 1 | 1, ((st + en) >> 1) + 1, en, k - A[nidx << 1].val);
    // }
};



int A[200200];
int P[200200];


signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n, K; cin >> n >> K;

    vector<pi> zip;

    for (int i = 1; i <= n; i++) {
        cin >> A[i];
        zip.push_back(pi(A[i], i));
    }

    sort(all(zip));

    for (int i = 1; i <= n; i++) {
        int x = lower_bound(all(zip), pi(A[i], i)) - zip.begin();

        if (x != 0 && zip[x - 1].first == A[i]) {
            P[i] = zip[x - 1].second;
        }
    }

    int res = inf;

    for (int le = 0, ri = 1e6; le <= ri;) {
        int mid = (le + ri) / 2;

        Segtree dp(n + 5);
        dp.update2(1, 0, n, 0, pi(0, 0));

        for (int i = 1; i <= n; i++) {
            int j = P[i];

            dp.update(1, 0, n, j, i - 1, 1);

            pi ret = dp.A[1].val;

            dp.update2(1, 0, n, i, pi(ret.first - mid, ret.second + 1));
        }

        pi ret = dp.solve(1, 0, n, n, n);
        res = min(res, mid * K + ret.first);

        if (ret.second >= K) {
            le = mid + 1;
        }
        else {
            ri = mid - 1;
        }
    }


    cout << res << '\n';




    return 0;
}