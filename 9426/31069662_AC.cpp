#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;


struct Segtree {
    struct Node {
        int val,lazy;
        Node(int val=0, int lazy=0) : val(val), lazy(lazy) {}
    };

    vector<Node> A;

    Segtree(int node_size) : A((node_size + 5) << 2) {}

    // Segtree(int st, int en, auto origin) : A((en-st + 5) << 2) {
        // init(1, st, en, origin);
    // }

    // void init(int nidx, int st, int en, auto origin) {
    //     if (st == en) {
    //         A[nidx].val = origin[st];
    //         return;
    //     }
    //     init(nidx<<1, st, (st+en)>>1, origin);
    //     init(nidx<<1|1, ((st+en)>>1)+1, en, origin);

    //     A[nidx].val = A[nidx<<1].val + A[nidx<<1|1].val;

    //     // A[nidx].val = min(A[nidx<<1].val, A[nidx<<1|1].val);

    //     // A[nidx].val = max(A[nidx<<1].val, A[nidx<<1|1].val);
    // }

    void clear() {
        fill(all(A), Node());
    }

    void prop(int nidx, int st, int en) {
        if (!A[nidx].lazy) return;
        A[nidx].val += (en-st+1)*A[nidx].lazy;

        // A[nidx].val = A[nidx].lazy;

        if (st != en) {
            A[nidx<<1].lazy += A[nidx].lazy;
            A[nidx<<1|1].lazy += A[nidx].lazy;
        }
        A[nidx].lazy = 0;
    }

    int sumq(int nidx, int st, int en, int le, int ri) {
        prop(nidx, st, en);
        if (st > ri || en < le || le > ri) return 0;
        if (le <= st && en <= ri) return A[nidx].val;
        return sumq(nidx<<1, st, (st+en)>>1, le, ri) + sumq(nidx<<1|1, ((st+en)>>1)+1, en, le, ri);
    }

    // int minq(int nidx, int st, int en, int le, int ri) {
    //     prop(nidx, st, en);
    //     if (st > ri || en < le || le > ri) return inf;
    //     if (le <= st && en <= ri) return A[nidx].val;
    //     return min(minq(nidx<<1, st, (st+en)>>1, le, ri),
    //     minq(nidx<<1|1, ((st+en)>>1)+1, en, le, ri));
    // }

    // int maxq(int nidx, int st, int en, int le, int ri) {
    //     prop(nidx, st, en);
    //     if (st > ri || en < le || le > ri) return minf;
    //     if (le <= st && en <= ri) return A[nidx].val;
    //     return max(maxq(nidx<<1, st, (st+en)>>1, le, ri),
    //     maxq(nidx<<1|1, ((st+en)>>1)+1, en, le, ri));
    // }

    void update(int nidx, int st, int en, int le, int ri, int val) {
        prop(nidx, st, en);
        if (st > ri || en < le || le > ri) return;
        if (le <= st && en <= ri) {
            A[nidx].val += (en-st+1)*val;

            // A[nidx].val = val;

            if (st != en) {
                A[nidx<<1].lazy += val;
                A[nidx<<1|1].lazy += val;
            }
            return;
        }
        update(nidx<<1, st, (st+en)>>1, le, ri, val);
        update(nidx<<1|1, ((st+en)>>1)+1, en, le, ri, val);
        A[nidx].val = A[nidx<<1].val + A[nidx<<1|1].val;
    }

    // find idx with k-th element
    int find_kth(int nidx, int st, int en, int k) {
        prop(nidx, st, en);
        if (k <= 0 || A[nidx].val < k) return -1;
        if (st == en) return st;
        prop(nidx<<1, st, (st+en)>>1);
        if (A[nidx<<1].val >= k) return find_kth(nidx<<1, st, (st+en)>>1, k);
        return find_kth(nidx<<1|1, ((st+en)>>1)+1, en, k - A[nidx<<1].val);
    }
};


signed main() {
    ios::sync_with_stdio(0); cin.tie(0);


    int n,K; cin>>n>>K;
    vector<int> A(n+5);
    for (int i=1; i<=n; i++) cin>>A[i];

    Segtree tree(65536);

    int res = 0;

    for (int le=1,ri=0; ri<n; tree.update(1,0,65536,A[le],A[le],-1), ++le) {
        while (ri-le < K-1) {
            ++ri;
            tree.update(1,0,65536,A[ri],A[ri],1);
        }
        res += tree.find_kth(1,0,65536, (K+1) / 2);
    }

    cout<<res<<'\n';

    return 0;
}