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
const int N = 1e5, sqn = 316;

int A[100100];
int mindiv[100100];
vector<int> adj[100100];
vector<int> Cnt(100100, 0);
int euler[300300];
pii eulerinv[100100];
int res, num;

void dfs(int cur, int p) {
    int tmp = cur;
    while (1) {
        res += Cnt[tmp];
        if (tmp == 1) break;
        tmp /= mindiv[tmp];
    }
    Cnt[A[cur]]++;
    euler[++num] = cur;
    eulerinv[cur].fi = num;
    bool leaf = true;
    for (auto &nxt : adj[cur]) {
        if (nxt == p) continue;
        leaf = false;
        dfs(nxt, cur);
        euler[++num] = cur;
        eulerinv[cur].se = num;
    }
    if (leaf) {
        euler[++num] = cur;
        eulerinv[cur].se = num;
    }
    Cnt[A[cur]]--;
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    for (int i=2; i<=N; i+=2) mindiv[i] = 2;
    for (int i=3; i<=N; i+=2) {
        if (mindiv[i]) continue;
        mindiv[i] = i;
        for (int j=i*i; j<=N; j+=i*2) {
            if (!mindiv[j]) mindiv[j] = i;
        }
    }
    int n; cin>>n;
    for (int i=1; i<=n; i++) cin>>A[i];
    for (int i=2; i<=n; i++) {
        int p; cin>>p;
        adj[p].pb(i);
    }
    dfs(1, 0);
    vector<pii> Q;
    for (int i=1; i<=n; i++) {
        Q.pb(eulerinv[i]);
    }
    sort(ahen(Q), [](pii &p, pii &q) {
        return p.fi/sqn != q.fi/sqn ? p.fi/sqn < q.fi/sqn : p.se < q.se;
    });
    int lp = Q[0].fi;
    int rp = lp-1;
    for (auto &q : Q) {
        while (q.fi < lp) {
            Cnt[A[euler[--lp]]]++;
        }
        while (q.se > rp) {
            Cnt[A[euler[++rp]]]++;
        }
        while (q.fi > lp) {
            Cnt[A[euler[lp++]]]--;
        }
        while (q.se < rp) {
            Cnt[A[euler[rp--]]]--;
        }
        int tmp = A[euler[q.fi]];
        int sum = 0;
        while (1) {
            sum += Cnt[tmp];
            if (tmp == 1) break;
            tmp /= mindiv[tmp];
        }
        res += (sum-2)/2;
    }
    cout<<res<<'\n';
    return 0;
}