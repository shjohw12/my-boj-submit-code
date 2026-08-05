#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;


const int MAXN = 1 << 19;

struct PST {
    // K = the number of trees
    // size = the number of nodes
    int st, en, K, size;
    int A[20 * MAXN];
    int lchd[20 * MAXN];
    int rchd[20 * MAXN];
    int root[MAXN + 5];

    void init(int st, int en) {
        this->st = st, this->en = en;
        K = 0, size = 1;
        init(0, st, en);
    }

    void init(int nidx, int st, int en) {
        A[nidx] = 0;
        if (st == en) {
            return;
        }
        int mid = (st + en) >> 1;

        init(lchd[nidx] = size++, st, mid);
        init(rchd[nidx] = size++, mid + 1, en);
    }

    // add new tree
    void add(int idx, int val) {
        ++K;
        A[root[K] = size] = A[root[K - 1]];
        lchd[size] = lchd[root[K - 1]];
        rchd[size] = rchd[root[K - 1]];
        update(size++, st, en, idx, val);
    }

    void update(int nidx, int st, int en, int idx, int val) {
        if (st == en) {
            A[nidx] += val;

            // A[nidx].val = val;

            return;
        }

        int mid = (st + en) >> 1;

        if (idx <= mid) {
            int lidx = lchd[nidx];
            lchd[nidx] = size;

            A[size] = A[lidx];
            lchd[size] = lchd[lidx];
            rchd[size] = rchd[lidx];

            update(size++, st, mid, idx, val);
        }
        else {
            int ridx = rchd[nidx];
            rchd[nidx] = size;

            A[size] = A[ridx];
            lchd[size] = lchd[ridx];
            rchd[size] = rchd[ridx];

            update(size++, mid + 1, en, idx, val);
        }

        A[nidx] = A[lchd[nidx]] + A[rchd[nidx]];
    }

    // k-th tree query
    int solve(int k, int le, int ri) {
        return solve(root[k], st, en, le, ri);
    }

    int solve(int nidx, int st, int en, int le, int ri) {
        if (st > ri || en < le || le > ri) {
            return 0;
        }
        if (le <= st && en <= ri) {
            return A[nidx];
        }
        int mid = (st + en) >> 1;
        return solve(lchd[nidx], st, mid, le, ri) + solve(rchd[nidx], mid + 1, en, le, ri);
    }

    // remove k trees most recently added
    void remove(int k) {
        size = root[K - k + 1];
        K -= k;
    }
} pst;


signed main() {
    ios::sync_with_stdio(0); cin.tie(0);



    pst.init(0, (1 << 19) - 1);

    int Q; cin >> Q;
    while (Q--) {
        int t; cin >> t;
        if (t == 1) {
            int x; cin >> x;
            pst.add(x, 1);
        }
        else if (t == 2) {
            int l, r, x; cin >> l >> r >> x;
            int res = 0;
            for (int le = 0, ri = (1 << 19) - 1, i = 18; i >= 0; i--) {

                int mid = (le + ri) / 2;

                // 왼쪽으로
                if (x & (1 << i)) {
                    if (pst.solve(r, le, mid) - pst.solve(l - 1, le, mid) > 0) {
                        res |= 1 << i;
                        ri = mid;
                    }
                    else {
                        le = mid + 1;
                    }
                }
                // 오른쪽으로
                else {
                    if (pst.solve(r, mid + 1, ri) - pst.solve(l - 1, mid + 1, ri) > 0) {
                        res |= 1 << i;
                        le = mid + 1;
                    }
                    else {
                        ri = mid;
                    }
                }
            }
            cout << (res ^ x) << '\n';
        }
        else if (t == 3) {
            int k; cin >> k;
            pst.remove(k);
        }
        else if (t == 4) {
            int l, r, x; cin >> l >> r >> x;
            cout << pst.solve(r, 0, x) - pst.solve(l - 1, 0, x) << '\n';
        }
        else if (t == 5) {
            int l, r, k; cin >> l >> r >> k;
            int res = -1;
            for (int le = 0, ri = (1 << 19) - 1; le <= ri;) {
                int mid = (le + ri) / 2;
                if (pst.solve(r, 0, mid) - pst.solve(l - 1, 0, mid) >= k) {
                    res = mid;
                    ri = mid - 1;
                }
                else {
                    le = mid + 1;
                }
            }
            assert(~res);
            cout << res << '\n';
        }
        else {
            throw;
        }
    }






    return 0;
}