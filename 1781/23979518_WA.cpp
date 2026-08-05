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

int n;
int tree[200200<<1];

int minquery(int le, int ri) {
    int ret = 1LL<<60;
    for (le+=n-1,ri+=n-1; le<=ri; le>>=1, ri>>=1) {
        if (le&1) ret=min(ret, tree[le++]);
        if (~ri&1) ret=min(ret, tree[ri--]);
    }
    return ret;
}

void update(int idx, int val) {
    tree[idx+=n-1] = val;
    for (idx>>=1; idx; idx>>=1) {
        tree[idx]=min(tree[idx<<1], tree[idx<<1|1]);
    }
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    cin>>n;
    pii A[200200];
    for (int i=1; i<=n; i++) cin>>A[i].se>>A[i].fi;
    sort(A+1, A+n+1, greater<pii>());

    int res=0;
    for (int i=1; i<=n; i++) {
        int le=1, ri=A[i].fi, idx=A[i].fi+1;
        while (le<=ri) {
            int mid=(le+ri)/2;
            if (!minquery(mid,A[i].fi)) {
                le=mid+1;
                idx=mid;
            }
            else {
                ri=mid-1;
            }
        }
        if (idx<=A[i].fi) {
            res+=A[i].se;
            update(idx, 1);
        }
    }
    cout<<res<<'\n';
    return 0;
}