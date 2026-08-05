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
int tree[100100];

int sumq(int idx) {
    int ret = 0;
    for (; idx; idx-=idx&-idx) {
        ret += tree[idx];
    }
    return ret;
}

void update(int idx, int val) {
    for (; idx<=n; idx+=idx&-idx) {
        tree[idx] += val;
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
        map<int,int> ma;
        int yes = 0;
        memset(tree, 0, sizeof tree);
        while (1) {
            while (rp-lp+1 < k-mid) {
                if (++ma[A[++rp]] == 1) {
                    update(A[rp], 1);
                }
            }
            int lo = ma.begin()->x;
            int hi = prev(ma.end())->x;
            int r = sumq(hi) - sumq(lo-1);
            if (hi-lo+1-r + max(0, k - (hi-lo+1)) <= mid) {
                yes = 1;
                break;
            }
            if (rp==2*n-1) break;
            if (--ma[A[lp]] == 0) {
                ma.erase(A[lp]);
                update(A[lp], -1);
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