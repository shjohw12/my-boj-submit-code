#include<bits/stdc++.h>
#define int long long
#define sz(x) (int)(x).size()
#define all(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define mt make_tuple
#define x first
#define y second
using namespace std;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;



signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    int n; cin>>n;
    int mintree[100100<<1];
    for (int i=1; i<=n; i++) {
        cin>>mintree[i+n-1];
    }
    for (int i=n-1; i; i--) mintree[i] = min(mintree[i<<1], mintree[i<<1|1]);
    auto minq = [&](int le, int ri) {
        int ret = inf;
        for (le+=n-1, ri+=n-1; le<=ri; le>>=1, ri>>=1) {
            if (le&1) ret = min(ret, mintree[le++]);
            if (~ri&1) ret = min(ret, mintree[ri--]);
        }
        return ret;
    };
    int sumtree[100100<<1];
    for (int i=1; i<n; i++) cin>>sumtree[i+n-2];
    for (int i=n-2; i; i--) sumtree[i] = sumtree[i<<1] + sumtree[i<<1|1];
    auto sumq = [&](int le, int ri) {
        int ret = 0;
        for (le+=n-2, ri+=n-2; le<=ri; le>>=1, ri>>=1) {
            if (le&1) ret += sumtree[le++];
            if (~ri&1) ret += sumtree[ri--];
        }
        return ret;
    };
    auto update = [&](int idx, int val) {
        sumtree[idx+=n-2] = val;
        for (idx>>=1; idx; idx>>=1) sumtree[idx] = sumtree[idx<<1] + sumtree[idx<<1|1];
    };
    int q; cin>>q;
    while (q--) {
        string _; int x,t; cin>>_>>x>>t;
        if (_[0]=='C') {
            int res = mintree[x+n-1];
            if (x > 1) {
                int le=1, ri=x-1, idx=x;
                while (le<=ri) {
                    int mid = le+ri>>1;
                    if (sumq(mid, x-1) <= t) {
                        idx=mid;
                        ri=mid-1;
                    }
                    else {
                        le=mid+1;
                    }
                }
                res = min(res, minq(idx, x));
            }
            if (x < n) {
                int le=x+1, ri=n, idx=x;
                while (le<=ri) {
                    int mid = le+ri>>1;
                    if (sumq(x, mid-1) <= t) {
                        idx=mid;
                        le=mid+1;
                    }
                    else {
                        ri=mid-1;
                    }
                }
                res = min(res, minq(x, idx));
            }
            cout<<res<<'\n';
        }
        else {
            update(x, t);
        }
    }
    return 0;
}