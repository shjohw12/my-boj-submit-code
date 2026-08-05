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
const int sq = 316;

struct query {
    int le, ri, idx;
};

int Cnt[2][1000100];

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n,k; cin>>n>>k;
    int A[100100];
    for (int i=1; i<=n; i++) cin>>A[i];
    int X[100100]; X[0] = 0;
    for (int i=1; i<=n; i++) {
        X[i] = X[i-1]^A[i];
    }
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
            --lp;
            ++Cnt[0][X[lp]];
            ++Cnt[1][X[lp-1]];
            cnt += Cnt[0][k^X[lp-1]];
        }
        while (rp < Q[i].ri) {
            ++rp;
            ++Cnt[0][X[rp]];
            ++Cnt[1][X[rp-1]];
            cnt += Cnt[1][k^X[rp]];
        }
        while (lp < Q[i].le) {
            cnt -= Cnt[0][k^X[lp-1]];
            --Cnt[0][X[lp]];
            --Cnt[1][X[lp-1]];
            ++lp;
        }
        while (rp > Q[i].ri) {
            cnt -= Cnt[1][k^X[rp]];
            --Cnt[0][X[rp]];
            --Cnt[1][X[rp-1]];
            --rp;
        }
        res[Q[i].idx] = cnt;
    }
    for (int i=1; i<=m; i++) cout<<res[i]<<'\n';
    return 0;
}