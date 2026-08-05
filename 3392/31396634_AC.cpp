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
        int val, cnt;
    };

    vector<Node> A;

    Segtree(int node_size) : A((node_size + 5) << 2) {}

    // Segtree(int st, int en, auto origin) : A((en - st + 5) << 2) {
    //     init(1, st, en, origin);
    // }

    // void init(int nidx, int st, int en, auto origin) {
    //     if (st == en) {
    //         A[nidx] = origin[st];
    //         return;
    //     }
    //     init(nidx << 1, st, (st + en) >> 1, origin);
    //     init(nidx << 1 | 1, ((st + en) >> 1) + 1, en, origin);
    //     A[nidx] = A[nidx << 1] + A[nidx << 1 | 1];
    //     // A[nidx] = min(A[nidx << 1], A[nidx << 1 | 1]);
    //     // A[nidx] = max(A[nidx << 1], A[nidx << 1 | 1]);
    // }

    // void clear() {
        // fill(all(A), 0);
    // }

    int sumq(int nidx, int st, int en, int le, int ri) {
        if (st > ri || en < le || le > ri) return 0;
        if (le <= st && en <= ri) return A[nidx].cnt;
        return sumq(nidx << 1, st, (st + en) >> 1, le, ri) + sumq(nidx << 1 | 1, ((st + en) >> 1) + 1, en, le, ri);
    }

    // int minq(int nidx, int st, int en, int le, int ri) {
    //     if (st > ri || en < le || le > ri) return inf;
    //     if (le <= st && en <= ri) return A[nidx];
    //     return min(minq(nidx << 1, st, (st + en) >> 1, le, ri),
    //         minq(nidx << 1 | 1, ((st + en) >> 1) + 1, en, le, ri));
    // }

    // int maxq(int nidx, int st, int en, int le, int ri) {
    //     if (st > ri || en < le || le > ri) return minf;
    //     if (le <= st && en <= ri) return A[nidx];
    //     return max(maxq(nidx << 1, st, (st + en) >> 1, le, ri),
    //         maxq(nidx << 1 | 1, ((st + en) >> 1) + 1, en, le, ri));
    // }

    void update(int nidx, int st, int en, int le, int ri, int val) {
        if (st > ri || en < le || le > ri) return;

        if (le <= st && en <= ri) {
            if (A[nidx].val == 0) {
                A[nidx] = { val, en - st + 1 };
            }
            else if (A[nidx].val + val == 0) {
                A[nidx] = { 0,0 };

                if (st != en) {
                    A[nidx].cnt = A[nidx << 1].cnt + A[nidx << 1 | 1].cnt;
                }
            }
            else A[nidx].val += val;
            return;
        }

        update(nidx << 1, st, (st + en) >> 1, le, ri, val);
        update(nidx << 1 | 1, ((st + en) >> 1) + 1, en, le, ri, val);
        if (A[nidx].val == 0) A[nidx].cnt = A[nidx << 1].cnt + A[nidx << 1 | 1].cnt;
    }

    // find idx with k-th element
    // int find_kth(int nidx, int st, int en, int k) {
    //     if (k <= 0 || A[nidx] < k) return -1;
    //     if (st == en) return st;
    //     if (A[nidx << 1] >= k) return find_kth(nidx << 1, st, (st + en) >> 1, k);
    //     return find_kth(nidx << 1 | 1, ((st + en) >> 1) + 1, en, k - A[nidx << 1]);
    // }
};


signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n; cin >> n;
    using qi = tuple<int, int, int, int>;
    vector<qi> A(2 * n);
    for (int i = 0; i < n; i++) {
        int x1, lo, x2, hi; cin >> x1 >> lo >> x2 >> hi;
        A[i << 1] = qi(x1, lo, hi, 1);
        A[i << 1 | 1] = qi(x2, lo, hi, 0);
    }

    sort(all(A), greater<qi>());

    int res = 0;

    Segtree tree(30030);

    for (int x = 0; x < 30000; x++) {
        while (sz(A) && get<0>(A.back()) == x) {
            auto [_, lo, hi, b] = A.back(); A.pop_back();
            // lo ~ hi - 1
            if (b) tree.update(1, 0, 30000, lo, hi - 1, 1);
            else tree.update(1, 0, 30000, lo, hi - 1, -1);
        }

        // 시작이 x인거 추가
        // 끝이 x인거 제거

        res += tree.sumq(1, 0, 30000, 0, 30000);
    }

    cout << res << '\n';

    return 0;
}