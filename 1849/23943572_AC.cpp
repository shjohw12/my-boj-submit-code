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

int sumquery(int le, int ri, int *T) {
    int ret=0;
    for (le+=n-1, ri+=n-1; le<=ri; le>>=1, ri>>=1) {
        if (le&1) ret+=T[le++];
        if (~ri&1) ret+=T[ri--];
    }
    return ret;
}


signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    cin>>n;
    int tree[200200];
    tree[n]=0;
    for (int i=1; i<n; i++) tree[n+i]=1;
    for (int i=n-1; i; i--) {
        tree[i]=tree[i<<1]+tree[i<<1|1];
    }
    int res[100100];
    for (int i=1; i<=n; i++) {
        int a; cin>>a;
        int le=1, ri=n,idx;
        while (le<=ri) {
            int mid=(le+ri)>>1;
            int sum = sumquery(1,mid,tree);
            if (sum>=a) {
                ri=mid-1;
                idx=mid;
            }
            else {
                le=mid+1;
            }
        }
        // printf("idx%lld\n", idx);
        res[idx] = i;
        for (idx+=n-1; idx; idx>>=1) {
            tree[idx]--;
        }
    }
    for (int i=1; i<=n; i++) {
        cout<<res[i]<<'\n';
    }
    return 0;
}