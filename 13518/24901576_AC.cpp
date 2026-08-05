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
const int sq = 447;

struct query {
    int le,ri,idx,x;
};

vector<int> adj[100100];
int euler[100100<<1];
pii einv[100100];
int par[21][100100];
int lv[100100];
int num;

void dfs(int cur, int p) {
    euler[++num] = cur;
    einv[cur].fi = num;
    for (auto &nxt : adj[cur]) {
        if (nxt == p) continue;
        lv[nxt] = lv[cur]+1;
        dfs(nxt, par[0][nxt]=cur);
    }
    euler[++num] = cur;
    einv[cur].se = num;
}

int lca(int a, int b) {
    if (lv[a] > lv[b]) swap(a, b);
    for (int i=20; i>=0; i--) {
        if (lv[a] <= lv[par[i][b]]) {
            b = par[i][b];
        }
    }
    if (a==b) return a;
    for (int i=20; i>=0; i--) {
        if (par[i][a] != par[i][b]) {
            a = par[i][a];
            b = par[i][b];
        }
    }
    return par[0][a];
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n; cin>>n;
    int A[100100];
    for (int i=1; i<=n; i++) cin>>A[i];
    for (int i=1; i<n; i++) {
        int a,b; cin>>a>>b;
        adj[a].pb(b); adj[b].pb(a);
    }
    lv[1] = 1;
    dfs(1, 0);
    for (int j=1; j<=20; j++) {
        for (int i=1; i<=n; i++) {
            par[j][i] = par[j-1][par[j-1][i]];
        }
    }
    int q; cin>>q;
    query Q[100100];
    for (int i=1; i<=q; i++) {
        int a,b; cin>>a>>b;
        int lcaa = lca(a, b);
        if (a == lcaa || b == lcaa) {
            if (einv[a].fi < einv[b].fi) {
                Q[i].le = einv[a].fi, Q[i].ri = einv[b].fi;
            }
            else {
                Q[i].le = einv[b].fi, Q[i].ri = einv[a].fi;
            }
            Q[i].x = 0;
        }
        else {
            if (einv[a].se < einv[b].fi) {
                Q[i].le = einv[a].se, Q[i].ri = einv[b].fi;
            }
            else {
                Q[i].le = einv[b].se, Q[i].ri = einv[a].fi;
            }
            Q[i].x = lcaa;
        }
        Q[i].idx = i;
    }
    sort(Q+1, Q+q+1, [](query &q1, query &q2) {
        return q1.le/sq != q2.le/sq ? q1.le/sq < q2.le/sq : q1.ri < q2.ri;
    });
    int lp = Q[1].le;
    int rp = lp-1;
    int res[100100];
    vector<int> Cnt(1000100, 0);
    vector<bool> odd(n+5, false);
    int cnt = 0;
    for (int i=1; i<=q; i++) {
        // printf("%lld %lld %lld\n", Q[i].le, Q[i].ri, Q[i].x);
        while (lp > Q[i].le) {
            lp--;
            if (odd[euler[lp]]) {
                if (!--Cnt[A[euler[lp]]]) cnt--;
            }
            else {
                if (!Cnt[A[euler[lp]]]) cnt++;
                ++Cnt[A[euler[lp]]];
            }
            odd[euler[lp]] = !odd[euler[lp]];
        }
        while (rp < Q[i].ri) {
            rp++;
            if (odd[euler[rp]]) {
                if (!--Cnt[A[euler[rp]]]) cnt--;
            }
            else {
                if (!Cnt[A[euler[rp]]]) cnt++;
                ++Cnt[A[euler[rp]]];
            }
            odd[euler[rp]] = !odd[euler[rp]];
        }
        while (lp < Q[i].le) {
            if (odd[euler[lp]]) {
                if (!--Cnt[A[euler[lp]]]) cnt--;
            }
            else {
                if (!Cnt[A[euler[lp]]]) cnt++;
                ++Cnt[A[euler[lp]]];
            }
            odd[euler[lp]] = !odd[euler[lp]];
            lp++;
        }
        while (rp > Q[i].ri) {
            if (odd[euler[rp]]) {
                if (!--Cnt[A[euler[rp]]]) cnt--;
            }
            else {
                if (!Cnt[A[euler[rp]]]) cnt++;
                ++Cnt[A[euler[rp]]];
            }
            odd[euler[rp]] = !odd[euler[rp]];
            rp--;
        }
        res[Q[i].idx] = cnt;
        if (Q[i].x && !Cnt[A[Q[i].x]]) res[Q[i].idx]++;
    }
    for (int i=1; i<=q; i++) cout<<res[i]<<'\n';
    return 0;
}