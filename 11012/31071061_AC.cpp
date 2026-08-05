#include<bits/stdc++.h>
// #define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;


const int N = 100100;

struct PST {
    struct Node {
        int le,ri,val;
    };

    Node A[20 * N];
    int root[N];
    // K : the number of trees, size : the number of nodes
    int st,en,K,size;


    void init(int st, int en) {
        K = 0; size = 1;
        this->st = st, this->en = en;
        _init(0, st, en);
    }

    void _init(int nidx, int st, int en) {
        A[nidx].val = 0;
        if (st == en) return;
        _init(A[nidx].le = size++, st, (st+en)>>1);
        _init(A[nidx].ri = size++, ((st+en)>>1)+1, en);
    }

    // add new tree
    void add(int idx, int val) {
        ++K;
        A[root[K] = size] = A[root[K-1]];
        update(size++, st, en, idx, val);
    }

    void update(int nidx, int st, int en, int idx, int val) {
        if (st == en) {
            A[nidx].val += val;

            // A[nidx].val = val;

            return;
        }
        if (idx <= ((st+en)>>1)) {
            int lidx = A[nidx].le;
            A[A[nidx].le = size] = A[lidx];
            update(size++, st, (st+en)>>1, idx, val);
        }
        else {
            int ridx = A[nidx].ri;
            A[A[nidx].ri = size] = A[ridx];
            update(size++, ((st+en)>>1)+1, en, idx, val);
        }
        A[nidx].val = A[A[nidx].le].val + A[A[nidx].ri].val;
    }

    // k-th tree query
    int sumq(int k, int le, int ri) {
        return _sumq(root[k], st, en, le, ri);
    }

    int _sumq(int nidx, int st, int en, int le, int ri) {
        if (st > ri || en < le || le > ri) return 0;
        if (le <= st && en <= ri) return A[nidx].val;
        return _sumq(A[nidx].le, st, (st+en)>>1, le, ri) + _sumq(A[nidx].ri, ((st+en)>>1)+1, en, le, ri);
    }

    // remove k trees most recently added
    void remove(int k) {
        if (k <= 0) return;
        size = root[K - k + 1];
        K -= k;
    }
} pst;


signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int TC; cin>>TC;
    while (TC--) {
        int n,m; cin>>n>>m;
        vector<pi> query(n);
        for (auto &[i,j] : query) cin>>i>>j;
        sort(all(query));
        pst.init(0, 100000);
        for (auto [i,j] : query) {
            pst.add(j,1);
        }
        int res = 0;
        while (m--) {
            int l,r,b,t; cin>>l>>r>>b>>t;
            r = lower_bound(all(query), pi(r, inf)) - query.begin();
            l = lower_bound(all(query), pi(l, minf)) - query.begin();
            res += pst.sumq(r, b, t) - pst.sumq(l, b, t);
        }
        cout<<res<<'\n';
    }



    return 0;
}