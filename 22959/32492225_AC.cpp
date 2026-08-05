#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;


int A[200200];

struct Mintree {
    vector<int> A;
    int node_size, bias;

    // Mintree(int st, int en) : node_size(en - st + 1), bias(-st), A((en - st + 1) * 2 + 5) {}

    Mintree(int st, int en, auto origin) : node_size(en - st + 1), bias(-st), A((en - st + 1) * 2 + 5) {
        for (int i = node_size, j = st; j <= en; i++, j++) {
            A[i] = origin[j];
        }

        for (int i = node_size - 1; i; i--) {
            A[i] = min(A[i << 1], A[i << 1 | 1]);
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
    //     for (le += node_size + bias, ri += node_size + bias; le <= ri; le >>= 1, ri >>= 1) {
    //         if (le & 1) ret += A[le++];
    //         if (~ri & 1) ret += A[ri--];
    //     }
    //     return ret;
    // }

    // min query
    int solve(int le, int ri) {
        int ret = inf;
        for (le += node_size + bias, ri += node_size + bias; le <= ri; le >>= 1, ri >>= 1) {
            if (le & 1) ret = min(ret, A[le++]);
            if (~ri & 1) ret = min(ret, A[ri--]);
        }
        return ret;
    }

    // max query
    // int solve(int le, int ri) {
    //     int ret = minf;
    //     for (le += node_size + bias, ri += node_size + bias; le <= ri; le >>= 1, ri >>= 1) {
    //         if (le & 1) ret = max(ret, A[le++]);
    //         if (~ri & 1) ret = max(ret, A[ri--]);
    //     }
    //     return ret;
    // }

    void update(int idx, int val) {
        A[idx += node_size + bias] = val;

        // A[idx += node_size + bias] += val;

        for (idx >>= 1; idx; idx >>= 1) {

            A[idx] = min(A[idx << 1], A[idx << 1 | 1]);

            // A[idx] = max(A[idx << 1], A[idx << 1 | 1]);
        }
    }
};

struct node {
    int pf, sf, mx, all;
};

node tree[200200 << 2];

void update(int nidx, int st, int en, int idx, int val) {
    if (st == en) {
        tree[nidx] = { val, val, val, val };
        return;
    }
    if (idx <= st + en >> 1) update(nidx << 1, st, st + en >> 1, idx, val);
    else update(nidx << 1 | 1, (st + en >> 1) + 1, en, idx, val);
    node &ln = tree[nidx << 1], &rn = tree[nidx << 1 | 1];
    tree[nidx] = { max(ln.pf, ln.all + rn.pf), max(rn.sf, rn.all + ln.sf),
    max(ln.sf + rn.pf, max(ln.mx, rn.mx)), ln.all + rn.all };
}

node sumq(int nidx, int st, int en, int le, int ri) {
    if (en < le || st > ri || le > ri) {
        return { minf, minf, minf, 0 };
    }
    if (le <= st && en <= ri) return tree[nidx];
    node ln = sumq(nidx << 1, st, st + en >> 1, le, ri);
    node rn = sumq(nidx << 1 | 1, (st + en >> 1) + 1, en, le, ri);
    return { max(ln.pf, ln.all + rn.pf), max(rn.sf, rn.all + ln.sf),
    max(ln.sf + rn.pf, max(ln.mx, rn.mx)), ln.all + rn.all };
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n; cin >> n;
    for (int i = 1; i <= n; i++) {
        cin >> A[i];
        update(1, 1, n, i, A[i]);
    }

    Mintree mxtree(1, n, A);


    int Q; cin >> Q;
    while (Q--) {
        int t, a, b; cin >> t >> a >> b;
        if (t == 1) {
            A[a] = b;
            mxtree.update(a, b);
            update(1, 1, n, a, b);
        }
        else {
            int L = a, R = a;
            for (int le = 1, ri = a - 1; le <= ri;) {
                int mid = (le + ri) / 2;
                if (mxtree.solve(mid, a) >= b) {
                    L = mid;
                    ri = mid - 1;
                }
                else {
                    le = mid + 1;
                }
            }

            for (int le = a + 1, ri = n; le <= ri;) {
                int mid = (le + ri) / 2;
                if (mxtree.solve(a, mid) >= b) {
                    R = mid;
                    le = mid + 1;
                }
                else {
                    ri = mid - 1;
                }
            }

            cout << sumq(1, 1, n, L, R).mx << '\n';
        }
    }



    return 0;
}