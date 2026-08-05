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
    bool operator <(const query &O)const{
        return le/sq != O.le/sq ? le/sq < O.le/sq : ri < O.ri;
    }
};

int tree[100100];
int sz;

int solve(int idx) {
    int ret = 0;
    while (idx>0) {
        ret += tree[idx];
        idx -= (idx&-idx);
    }
    return ret;
}

void update(int idx, int val) {
    while (idx<=sz) {
        tree[idx] += val;
        idx += (idx&-idx);
    }
}

int main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n,m; cin>>n>>m;
    int A[100100];
    vector<int> zip;
    for (int i=1; i<=n; i++) {
        cin>>A[i];
        zip.pb(A[i]);
    }
    sort(ahen(zip));
    zip.erase(unique(ahen(zip)), zip.end());
    sz = zmrl(zip);
    query Q[100100];
    for (int i=1; i<=m; i++) {
        cin>>Q[i].le>>Q[i].ri;
        Q[i].idx = i;
    }
    sort(Q+1, Q+m+1);
    int lp=Q[1].le;
    int rp=lp-1;
    ll ans[100100];
    ll res=0;
    for (int i=1; i<=m; i++) {
        int cnt = 0 ;
        while (Q[i].le < lp) {
            assert((++cnt) <= n);
            int idx = lower_bound(ahen(zip), A[--lp]) - zip.begin() + 1;
            res += solve(idx-1);
            update(idx, 1);
        }
        cnt=0;
        while (Q[i].ri > rp) {
            assert((++cnt) <= n);
            int idx = lower_bound(ahen(zip), A[++rp]) - zip.begin() + 1;
            res += tree[sz] - solve(idx);
            update(idx, 1);
        }
        cnt=0;
        while (Q[i].le > lp) {
            assert((++cnt) <= n);
            int idx = lower_bound(ahen(zip), A[lp++]) - zip.begin() + 1;
            res -= solve(idx-1);
            update(idx, -1);
        }
        cnt=0;
        while (Q[i].ri < rp) {
            assert((++cnt) <= n);
            int idx = lower_bound(ahen(zip), A[rp--]) - zip.begin() + 1;
            res -= tree[sz] - solve(idx);
            update(idx, -1);
        }
        ans[Q[i].idx] = res;
    }
    for (int i=1; i<=m; i++) cout<<ans[i]<<'\n';
    return 0;
}