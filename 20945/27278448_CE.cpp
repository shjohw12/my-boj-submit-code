#pragma GCC optimize("Ofast")
#pragma GCC target("sse,sse2,sse3,ssse3,sse4,popcnt,abm,mmx,avx,tune=native")
#include<bits/stdc++.h>
// #define int long long
#define double long double
#define sz(x) (int)(x).size()
#define all(x) (x).begin(),(x).end()
#define pb push_back
#define x first
#define y second
using namespace std;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

int n;
int A[100100<<1];
int tree[100100<<1];

int sumq(int le, int ri) {
    int ret = 0;
    for (le+=n-1,ri+=n-1; le<=ri; le>>=1,ri>>=1) {
        if (le&1) ret += tree[le++];
        if (~ri&1) ret += tree[ri--];
    }
    return ret;
}

void update(int idx, int val) {
    tree[idx+=n-1] = val;
    for (idx>>=1; idx; idx>>=1) {
        tree[idx] = tree[idx<<1] + tree[idx<<1|1];
    }
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    cout<<fixed<<setprecision(10);
    int k; cin>>n>>k;
    for (int i=1; i<=n; i++) cin>>A[i];
    memcpy(A+n+1, A+1, sizeof(int)*(n-1));
    int here = k;
    for (int le=0,ri=k-1; le<=ri;) {
        int mid = le+ri>>1;
        int lp=1, rp=0;
        multiset<int> Cnt;
        int yes = 0;
        memset(tree, 0, sizeof tree);
        while (1) {
            while (rp-lp+1 < k-mid) {
                Cnt.insert(A[++rp]);
                if (Cnt.count(A[rp]) == 1) {
                    update(A[rp], 1);
                }
            }
            int lo = *Cnt.begin();
            int hi = *prev(Cnt.end());
            int r = sumq(lo, hi);
            if (hi-lo+1-r + max(0LL, k - (hi-lo+1)) <= mid) {
                yes = 1;
                break;
            }
            if (rp==2*n-1) break;
            Cnt.erase(Cnt.find(A[lp]));
            if (Cnt.count(A[lp]) == 0) {
                update(A[lp], 0);
            }
            ++lp;
        }
        if (yes) {
            here=mid;
            ri=mid-1;
        }
        else {
            le=mid+1;
        }
    }
    cout<<here<<'\n';
    return 0;
}