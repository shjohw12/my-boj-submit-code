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
const int sq = 316, N = 1e5;

struct query {
    int le,ri,idx;
};

int tree[100100<<1];

int solve(int le, int ri) {
    le = max(le, 0LL);
    ri = min(ri, N);
    int ret = 0;
    for (le+=N-1, ri+=N-1; le<=ri; le>>=1, ri>>=1) {
        if (le&1) ret += tree[le++];
        if (~ri&1) ret += tree[ri--];
    }
    return ret;
}

void update(int idx, int val) {
    for (idx+=N-1; idx; idx>>=1) tree[idx] += val;
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n,k; cin>>n>>k;
    int A[100100];
    for (int i=1; i<=n; i++) cin>>A[i];
    int m; cin>>m;
    query Q[100100];
    for (int i=1; i<=m; i++) {
        cin>>Q[i].le>>Q[i].ri;
        Q[i].idx = i;
    }
    sort(Q+1, Q+m+1, [](query &p, query &q) {
        return p.le/sq != q.le/sq ? p.le/sq < q.le/sq : p.ri < q.ri;
    });
    int lp = Q[1].le;
    int rp = lp-1;
    int res[100100];
    int cnt = 0;
    for (int i=1; i<=m; i++) {
        while (lp > Q[i].le) {
            lp--;
            cnt += solve(A[lp]-k, A[lp]+k);
            update(A[lp], 1);
        }
        while (rp < Q[i].ri) {
            rp++;
            cnt += solve(A[rp]-k, A[rp]+k);
            update(A[rp], 1);
        }
        while (lp < Q[i].le) {
            update(A[lp], -1);
            cnt -= solve(A[lp]-k, A[lp]+k);
            lp++;
        }
        while (rp > Q[i].ri) {
            update(A[rp], -1);
            cnt -= solve(A[rp]-k, A[rp]+k);
            rp--;
        }
        res[Q[i].idx] = cnt;
    }
    for (int i=1; i<=m; i++) cout<<res[i]<<'\n';
    return 0;
}