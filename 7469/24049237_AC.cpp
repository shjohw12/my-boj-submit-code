#include<bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define fi first
#define se second
using namespace std;
using pii = pair<int,int>;
const int inf = 1e9;

int n;
vector<int> tree[100100<<1];

int solve(int le, int ri, int val) {
    int ret = 0;
    for (le+=n-1, ri+=n-1; le<=ri; le>>=1, ri>>=1) {
        if (le&1) {
            ret += upper_bound(ahen(tree[le]), val) - tree[le].begin();
            le++;
        }
        if (~ri&1) {
            ret += upper_bound(ahen(tree[ri]), val) - tree[ri].begin();
            ri--;
        }
    }
    return ret;
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int m; cin>>n>>m;
    for (int i=0; i<n; i++) {
        int a; cin>>a;
        tree[n+i].pb(a);
    }
    for (int i=n-1; i; i--) {
        tree[i].resize(zmrl(tree[i<<1])+zmrl(tree[i<<1|1]));
        merge(ahen(tree[i<<1]), ahen(tree[i<<1|1]), tree[i].begin());
    }
    while (m--) {
        int a,b,c; cin>>a>>b>>c;
        int le=-inf, ri=inf, res;
        while (le<=ri) {
            int mid=le+ri>>1;
            if (solve(a,b,mid)>=c) {
                ri=mid-1;
                res=mid;
            }
            else {
                le=mid+1;
            }
        }
        cout<<res<<'\n';
    }
    return 0;
}