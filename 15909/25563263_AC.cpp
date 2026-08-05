#include<bits/stdc++.h>
#define int long long
#define zmrl(x) signed((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define mt make_tuple
#define fi first
#define se second
using namespace std;
using pi = pair<int,int>;

const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;
const int N = 1<<17;
const int sq = 512;

struct query {
    int le,ri,zidx,idx;
};

int n;
int A[N+5];
int Sum[N+5];
int euler[2*N+5];
pi einv[N+5];
int num;
vector<int> zip;

void dfs(int cur, int sum) {
    zip.pb(Sum[cur]=sum);
    euler[++num] = cur;
    einv[cur].fi = num;
    if (cur<<1 < 1<<n) {
        dfs(cur<<1, sum+A[cur<<1]);
        dfs(cur<<1|1, sum+A[cur<<1|1]);
    }
    euler[++num] = cur;
    einv[cur].se = num;
}

signed main() {
    ios_base::sync_with_stdio(0); cin.tie(0);
    cin>>n;
    for (int i=1; i<1<<n; i++) cin>>A[i];
    dfs(1, A[1]);
    sort(ahen(zip));
    zip.erase(unique(ahen(zip)), zip.end());
    int q; cin>>q;
    vector<query> Q;
    vector<int> res(q+5, 0);
    for (int i=1; i<=q; i++) {
        int a,b; cin>>a>>b;
        int idx = lower_bound(ahen(zip), b+Sum[a>>1]) - zip.begin();
        if (idx < zmrl(zip) && zip[idx] == b+Sum[a>>1]) {
            Q.pb({einv[a].fi, einv[a].se, idx, i});
        }
        int cur = a;
        while (cur != 1) {
            int par = cur>>1;
            if (cur != a && Sum[a] - Sum[par] == b) res[i]++;
            int x = par<<1 == cur ? par<<1|1 : par<<1;
            idx = lower_bound(ahen(zip), b+Sum[par]+Sum[par>>1]-Sum[a]) - zip.begin();
            if (idx < zmrl(zip) && zip[idx] == b+Sum[par]+Sum[par>>1]-Sum[a]) {
                Q.pb({einv[x].fi, einv[x].se, idx, i});
            }
            cur>>=1;
        }
        if (a != 1 && Sum[a] == b) res[i]++;
    }
    for (int i=1; i<1<<n; i++) {
        Sum[i] = lower_bound(ahen(zip), Sum[i]) - zip.begin();
    }
    sort(ahen(Q), [](query &q1, query &q2) {
        return q1.le/sq != q2.le/sq ? q1.le/sq < q2.le/sq : q1.ri < q2.ri;
    });
    int lp = Q[0].le;
    int rp = lp-1;
    vector<int> Cnt(N+5, 0);
    for (auto &[le, ri, zidx, idx] : Q) {
        while (le<lp) {
            ++Cnt[Sum[euler[--lp]]];
        }
        while (ri>rp) {
            ++Cnt[Sum[euler[++rp]]];
        }
        while (le>lp) {
            --Cnt[Sum[euler[lp++]]];
        }
        while (ri<rp) {
            --Cnt[Sum[euler[rp--]]];
        }
        res[idx] += Cnt[zidx]>>1;
    }
    for (int i=1; i<=q; i++) cout<<res[i]<<'\n';
    return 0;
}