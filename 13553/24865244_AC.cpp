#include<bits/stdc++.h>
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

int tree[100100];

int solve(int idx) {
    idx = min(idx, N);
    idx = max(idx, 0);
    int ret = 0;
    while (idx > 0) {
        ret += tree[idx];
        idx -= idx&-idx;
    }
    return ret;
}

void update(int idx, int val) {
    while (idx <= N) {
        tree[idx] += val;
        idx += idx&-idx;
    }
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
    long long res[100100];
    long long cnt = 0;
    for (int i=1; i<=m; i++) {
        while (lp > Q[i].le) {
            lp--;
            cnt += solve(A[lp]+k) - solve(A[lp]-k-1);
            update(A[lp], 1);
        }
        while (rp < Q[i].ri) {
            rp++;
            cnt += solve(A[rp]+k) - solve(A[rp]-k-1);
            update(A[rp], 1);
        }
        while (lp < Q[i].le) {
            update(A[lp], -1);
            cnt -= solve(A[lp]+k) - solve(A[lp]-k-1);
            lp++;
        }
        while (rp > Q[i].ri) {
            update(A[rp], -1);
            cnt -= solve(A[rp]+k) - solve(A[rp]-k-1);
            rp--;
        }
        res[Q[i].idx] = cnt;
    }
    for (int i=1; i<=m; i++) cout<<res[i]<<'\n';
    return 0;
}