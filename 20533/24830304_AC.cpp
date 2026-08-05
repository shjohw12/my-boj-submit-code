#include<bits/stdc++.h>
#define int long long
#define zmrl(x) signed((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define fi first
#define se second
using namespace std;
using pii = pair<int,int>;
const int inf = 2e8;

int n;
int tree[500500<<1];

int solve(int le, int ri) {
    int ret = inf;
    for (le+=n-2, ri+=n-2; le<=ri; le>>=1, ri>>=1) {
        if (le&1) ret = min(ret, tree[le++]);
        if (~ri&1) ret = min(ret, tree[ri--]);
    }
    return ret;
}

int Find(int le, int ri, int val) {
    if (le > ri) return n;
    if (le == ri) {
        return tree[le+n-2] < val ? le : n;
    }
    int L = solve(le, le+ri>>1), R = solve((le+ri>>1)+1, ri);
    if (R < val) return Find((le+ri>>1)+1, ri, val);
    if (L >= val) return n;
    return Find(le, le+ri>>1, val);
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    cin>>n;
    int A[500500];
    for (int i=1; i<=n; i++) cin>>A[i];
    sort(A+1, A+n+1);
    for (int i=1; i<n; i++) {
        tree[i+n-2] = A[i+1]-A[i];
    }
    for (int i=n-2; i>=1; i--) {
        tree[i] = min(tree[i<<1], tree[i<<1|1]);
    }
    int p = A[1]+A[2]+A[3]+A[4]-A[5];
    int res = -1;
    for (int i=6; i<n; i++) {
        int idx = lower_bound(A+i, A+n+1, p) - A - 1;
        if (idx < i) {
            p += 2*A[i-1] - A[i] - A[i-5];
            continue;
        }
        int idx2 = idx;
        if (idx != n) idx2 = lower_bound(A+idx+1, A+n+1, A[idx]+A[i-1]) - A - 1;
        if (idx2 <= idx) {
            idx = Find(i, idx-1, A[i-1]);
            if (idx != n) {
                res = max(res, p + 2*A[i-1] + A[idx] + A[idx+1]);
            }
            p += 2*A[i-1] - A[i] - A[i-5];
            continue;
        }
        res = max(res, p + 2*A[i-1] + A[idx] + A[idx2]);
        p += 2*A[i-1] - A[i] - A[i-5];
    }
    cout<<res<<'\n';
    return 0;
}