#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;


const int mod = int(1e9) + 7;


struct SEG {
    int node_size, bias;
    vector<int> A;

    SEG(int st, int en) : node_size(en - st + 1), bias(-st), A(node_size * 2 + 5) {}

    SEG(int st, int en, auto origin) : node_size(en - st + 1), bias(-st), A(node_size * 2 + 5) {
        for (int i = node_size, j = st; j <= en; i++, j++) {
            A[i] = origin[j];
        }
        for (int i = node_size - 1; i; i--) {
            A[i] = A[i << 1] + A[i << 1 | 1];
        }
    }

    int solve(int le, int ri) {
        int ret = 0;
        for (le += node_size + bias, ri += node_size + bias; le <= ri; le >>= 1, ri >>= 1) {
            if (le & 1) {
                ret += A[le++];
            }
            if (~ri & 1) {
                ret += A[ri--];
            }
        }
        return ret;
    }

    void update(int idx, int val) {
        A[idx += node_size + bias] = val;

        // A[idx += node_size + bias] += val;

        for (idx >>= 1; idx; idx >>= 1) {
            A[idx] = A[idx << 1] + A[idx << 1 | 1];
        }
    }
};


struct LSEG {
    int st, en;
    vector<int> A, lazy;

    LSEG(int st, int en) : st(st), en(en), A((en - st + 1) * 4 + 5), lazy((en - st + 1) * 4 + 5) {}

    LSEG(int st, int en, auto origin) : st(st), en(en), A((en - st + 1) * 4 + 5), lazy((en - st + 1) * 4 + 5) {
        init(1, st, en, origin);
    }

    void init(int nidx, int st, int en, auto origin) {
        if (st == en) {
            A[nidx] = origin[st];
            return;
        }
        int mid = (st + en) >> 1;

        init(nidx << 1, st, mid, origin);
        init(nidx << 1 | 1, mid + 1, en, origin);

        A[nidx] = A[nidx << 1] + A[nidx << 1 | 1];
    }

    void prop(int nidx, int st, int en) {
        if (lazy[nidx] == 0) {
            return;
        }
        // A[nidx] += (en - st + 1) * lazy[nidx];
//
        A[nidx] += lazy[nidx];

        if (st != en) {
            lazy[nidx << 1] += lazy[nidx];
            lazy[nidx << 1 | 1] += lazy[nidx];

            // lazy[nidx << 1] = lazy[nidx];
            // lazy[nidx << 1 | 1] = lazy[nidx];
        }
        lazy[nidx] = 0;
    }

    int solve(int le, int ri) {
        return solve(1, st, en, le, ri);
    }

    int solve(int nidx, int st, int en, int le, int ri) {
        prop(nidx, st, en);
        if (st > ri || en < le || le > ri) {
            return inf;
        }
        if (le <= st && en <= ri) {
            return A[nidx];
        }
        int mid = (st + en) >> 1;
        return min(solve(nidx << 1, st, mid, le, ri), solve(nidx << 1 | 1, mid + 1, en, le, ri));
    }

    void update(int le, int ri, int val) {
        update(1, st, en, le, ri, val);
    }

    void update(int nidx, int st, int en, int le, int ri, int val) {
        prop(nidx, st, en);
        if (st > ri || en < le || le > ri) {
            return;
        }
        if (le <= st && en <= ri) {
            // A[nidx] += (en - st + 1) * val;
//
            A[nidx] += val;

            if (st != en) {
                lazy[nidx << 1] += val;
                lazy[nidx << 1 | 1] += val;

                // lazy[nidx << 1] = val;
                // lazy[nidx << 1 | 1] = val;
            }
            return;
        }

        int mid = (st + en) >> 1;

        update(nidx << 1, st, mid, le, ri, val);
        update(nidx << 1 | 1, mid + 1, en, le, ri, val);

        A[nidx] = min(A[nidx << 1], A[nidx << 1 | 1]);
    }

    // int find_kth(int k) {
    //     return find_kth(1, st, en, k);
    // }

    // int find_kth(int nidx, int st, int en, int k) {
    //     prop(nidx, st, en);

    //     if (st == en) {
    //         return st;
    //     }

    //     int mid = (st + en) >> 1;
    //     prop(nidx << 1, st, mid);

    //     if (A[nidx << 1] >= k) {
    //         return find_kth(nidx << 1, st, mid, k);
    //     }
    //     return find_kth(nidx << 1 | 1, mid + 1, en, k - A[nidx << 1]);
    // }
};


char buf[300300];
int A[300300];

const int MAXN = 300300;

int fact[MAXN + 5] = { 1,1 };
int inv[MAXN + 5] = { 1,1 };
int fact_inv[MAXN + 5] = { 1,1 };

void init() {
    for (int i = 2; i <= MAXN; i++) {
        fact[i] = ll(fact[i - 1]) * i % mod;
    }
    for (int i = 2; i <= MAXN; i++) {
        inv[i] = ll(inv[mod % i]) * (mod - mod / i) % mod;
    }
    for (int i = 2; i <= MAXN; i++) {
        fact_inv[i] = ll(fact_inv[i - 1]) * inv[i] % mod;
    }
}

int comb(int n, int r) {
    return n >= r && r >= 0 ? ll(fact[n]) * fact_inv[n - r] % mod * fact_inv[r] % mod : 0;
}

int perm(int n, int r) {
    return n >= r && r >= 0 ? ll(fact[n]) * fact_inv[n - r] % mod : 0;
}




struct node {
    int pf, sf, mx, all;
};

node tree[300300 * 4];

void init(int nidx, int st, int en) {
    if (st == en) {
        tree[nidx] = { A[st], A[st], A[st], A[st] };
        return;
    }

    int mid = (st + en) / 2;

    init(nidx << 1, st, mid);
    init(nidx << 1 | 1, mid + 1, en);

    node &ln = tree[nidx << 1], &rn = tree[nidx << 1 | 1];

    tree[nidx].pf = max(ln.pf, ln.all + rn.pf);
    tree[nidx].sf = max(rn.sf, rn.all + ln.sf);
    tree[nidx].mx = max({ ln.mx, rn.mx, ln.sf + rn.pf });
    tree[nidx].all = ln.all + rn.all;
}

node solve(int nidx, int st, int en, int le, int ri) {
    if (le > ri || st > ri || en < le) {
        return { minf, minf, minf, 0 };
    }

    if (le <= st && en <= ri) {
        return tree[nidx];
    }

    node ret;

    int mid = (st + en) / 2;

    node ln = solve(nidx << 1, st, mid, le, ri), rn = solve(nidx << 1 | 1, mid + 1, en, le, ri);

    ret.pf = max(ln.pf, ln.all + rn.pf);
    ret.sf = max(rn.sf, rn.all + ln.sf);
    ret.mx = max({ ln.mx, rn.mx, ln.sf + rn.pf });
    ret.all = ln.all + rn.all;

    return ret;
}

void update(int nidx, int st, int en, int idx, int val) {
    if (st == en) {
        tree[nidx] = { val,val,val,val };
        return;
    }


    int mid = (st + en) / 2;

    if (idx <= mid) {
        update(nidx << 1, st, mid, idx, val);
    }
    else {
        update(nidx << 1 | 1, mid + 1, en, idx, val);
    }

    node &ln = tree[nidx << 1], &rn = tree[nidx << 1 | 1];

    tree[nidx].pf = max(ln.pf, ln.all + rn.pf);
    tree[nidx].sf = max(rn.sf, rn.all + ln.sf);
    tree[nidx].mx = max({ ln.mx, rn.mx, ln.sf + rn.pf });
    tree[nidx].all = ln.all + rn.all;
}



signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    init();


    int n; cin >> n >> (buf + 1);

    SEG tree1(1, n), tree2(1, n), tree3(1, n);

    LSEG tree4(1, n);

    for (int i = 1; i <= n; i++) {
        if (buf[i] == '(') {
            tree1.update(i, 1);
            tree2.update(i, 1);
            tree4.update(i, n, 1);
            A[i] = 1;
        }
        else {
            tree1.update(i, -1);
            tree3.update(i, 1);
            tree4.update(i, n, -1);
            A[i] = -1;
        }
    }

    init(1, 1, n);

    int Q; cin >> Q;
    while (Q--) {
        int t; cin >> t;
        if (t == 1) {
            int k; cin >> k;
            if (buf[k] == '(') {
                tree1.update(k, -1);
                tree2.update(k, 0);
                tree3.update(k, 1);
                tree4.update(k, n, -2);
                update(1, 1, n, k, -1);
                buf[k] = ')';
            }
            else {
                tree1.update(k, 1);
                tree2.update(k, 1);
                tree3.update(k, 0);
                tree4.update(k, n, 2);

                update(1, 1, n, k, 1);

                buf[k] = '(';
            }
        }
        else {
            int l, r; cin >> l >> r;


            if (tree4.solve(1, l - 1) < 0 || solve(1, 1, n, r + 1, n).sf > 0) {
                cout << 0 << '\n';
                continue;
            }


            int used = tree3.solve(1, l - 1) + tree3.solve(r + 1, n);

            // cout << used << '\n';


            if (used > n / 2 || tree2.solve(1, l - 1) + tree2.solve(r + 1, n) > n / 2) {
                cout << 0 << '\n';
                continue;
            }

            int N = n / 2 - used;
            int M = r - l + 1 - N;

            int K = tree1.solve(1, l - 1);

            // cout << N << ' ' << M << ' ' << K << endl;

            if (N <= M + K) {
                int res = comb(N + M, N);
                res -= comb(N + M, M + K + 1);
                if (res < 0) {
                    res += mod;
                }
                cout << res << '\n';
            }
            else {
                cout << 0 << '\n';
            }
        }
    }





    return 0;
}