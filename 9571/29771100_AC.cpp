#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

// 바텀업

struct Segtree {
    vector<int> A;
    int node_size, base;

    // Segtree(int st, int en) : node_size(en-st+1), base(st) {
        // A.resize((node_size + 5) << 1);
    // }

    Segtree(int st, int en, auto origin) : node_size(en-st+1), base(st) {
        A.resize((node_size + 5) << 1);
        for (int i=node_size, j=st; j<=en; i++, j++) {
            A[i] = origin[j];
        }
        // for (int i=node_size-1; i; i--) {
        //     A[i] = A[i<<1] + A[i<<1|1];
        // }
        // for (int i=node_size-1; i; i--) {
            // A[i] = min(A[i<<1], A[i<<1|1]);
        // }
        for (int i=node_size-1; i; i--) {
            A[i] = max(A[i<<1], A[i<<1|1]);
        }
    }

    // int sumq(int le, int ri) {
    //     int ret = 0;
    //     for (le+=node_size-base, ri+=node_size-base; le<=ri; le>>=1, ri>>=1) {
    //         if (le&1) ret += A[le++];
    //         if (~ri&1) ret += A[ri--];
    //     }
    //     return ret;
    // }

    // int minq(int le, int ri) {
    //     int ret = inf;
    //     for (le+=node_size-base, ri+=node_size-base; le<=ri; le>>=1, ri>>=1) {
    //         if (le&1) ret = min(ret, A[le++]);
    //         if (~ri&1) ret = min(ret, A[ri--]);
    //     }
    //     return ret;
    // }

    int maxq(int le, int ri) {
        int ret = minf;
        for (le+=node_size-base, ri+=node_size-base; le<=ri; le>>=1, ri>>=1) {
            if (le&1) ret = max(ret, A[le++]);
            if (~ri&1) ret = max(ret, A[ri--]);
        }
        return ret;
    }

    void update(int idx, int val) {
        A[idx+=node_size-base] = val;
        // A[idx+=node_size-base] += val;
        for (idx>>=1; idx; idx>>=1) {
            // A[idx] = A[idx<<1] + A[idx<<1|1];
            // A[idx] = min(A[idx<<1], A[idx<<1|1]);
            A[idx] = max(A[idx<<1], A[idx<<1|1]);
        }
    }
};

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n,D; cin>>n>>D;
    vector<pi> v(n);
    vector<int> zip;
    for (auto &[x,h] : v) {
        cin>>x>>h;
        zip.push_back(x);
    }
    sort(all(zip));
    vector<int> H(n);
    for (auto &[x,h] : v) {
        int idx = lower_bound(all(zip), x) - zip.begin();
        H[idx] = h;
    }
    Segtree tree(0, n-1, H.begin());

    int res = 0;

    for (auto &[x,h] : v) {
        int le = lower_bound(all(zip), x-D) - zip.begin();
        int ri = lower_bound(all(zip), x) - zip.begin() - 1;
        if (tree.maxq(le, ri) < 2*h) continue;
        le = upper_bound(all(zip), x) - zip.begin();
        ri = upper_bound(all(zip), x+D) - zip.begin() - 1;
        if (tree.maxq(le, ri) < 2*h) continue;
        ++res;
    }

    cout<<res<<'\n';

    return 0;
}