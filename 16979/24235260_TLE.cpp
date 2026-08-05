#pragma GCC optimize("Ofast")
#pragma GCC optimize("unroll-loops")
#pragma GCC target("sse,sse2,sse3,ssse3,sse4,avx,avx2")
#include<bits/stdc++.h>
#define zmrl(x) int((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define fi first
#define se second
using namespace std;
using pii = pair<int,int>;
using ll = long long;
const int sq = 316;

struct query {
    int le,ri,idx;
};

int tree[100100<<1];
int sz;

int solve(int le, int ri) {
    int ret = 0;
    for (le+=sz, ri+=sz; le<=ri; le>>=1, ri>>=1) {
        if (le&1) ret += tree[le++];
        if (~ri&1) ret += tree[ri--];
    }
    return ret;
}

void update(int idx, int val) {
    for (idx+=sz; idx; idx>>=1) {
        tree[idx] += val;
    }
}

int main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n,m; cin>>n>>m;
    int A[100100];
    vector<int> zip(n);
    for (int i=1; i<=n; i++) {
        cin>>A[i];
        zip[i-1]=A[i];
    }
    sort(ahen(zip));
    zip.erase(unique(ahen(zip)), zip.end());
    sz = zmrl(zip);
    vector<query> Q(m);
    for (int i=0; i<m; i++) {
        cin>>Q[i].le>>Q[i].ri;
        Q[i].idx = i+1;
    }
    sort(ahen(Q), [](query &p, query &q){
        return p.le/sq != q.le/sq ? p.le/sq < q.le/sq : p.ri < q.ri;
    });
    int lp=1, rp=0;
    vector<ll> ans(m+5);
    ll res=0;
    for (auto &q : Q) {
        while (q.le < lp) {
            int idx = lower_bound(ahen(zip), A[--lp]) - zip.begin();
            res += solve(0, idx-1);
            update(idx, 1);
        }
        while (q.ri > rp) {
            int idx = lower_bound(ahen(zip), A[++rp]) - zip.begin();
            res += solve(idx+1, sz-1);
            update(idx, 1);
        }
        while (q.le > lp) {
            int idx = lower_bound(ahen(zip), A[lp++]) - zip.begin();
            res -= solve(0, idx-1);
            update(idx, -1);
        }
        while (q.ri < rp) {
            int idx = lower_bound(ahen(zip), A[rp--]) - zip.begin();
            res -= solve(idx+1, sz-1);
            update(idx, -1);
        }
        ans[q.idx] = res;
    }
    for (int i=1; i<=m; i++) cout<<ans[i]<<'\n';
    return 0;
}