#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
typedef pair <pii, ll> pp;
const int N = 2e5+5;
const ll inf = 1e18;

int A[55][55];
pii par[55][55];
ll dp[55][55];
queue <pii> q;
int main() {
    int n; scanf("%d", &n);
    for (int i=1; i<=n; i++) {
        for (int j=1; j<=n; j++) {
            A[i][j] = 1;
            dp[i][j] = inf;
        }
    }
    pii st, en; scanf("%d%d%d%d", &st.fi, &st.se, &en.fi, &en.se);
    ll k; scanf("%lld", &k);
    int num; scanf("%d", &num);
    while (num--) {
        int m, pr, pc; scanf("%d%d%d", &m,&pr,&pc);
        while (--m) {
            int r,c; scanf("%d%d",&r,&c);
            if (pr==r) {
                for (int i=min(c,pc); i<=max(c,pc); i++) A[r][i] = 2;
            }
            else {
                for (int i=min(r,pr); i<=max(r,pr); i++) A[i][c] = 2;
            }
            pr = r, pc = c;
        }
    }
    dp[st.fi][st.se] = 1;
    q.push({st.fi, st.se});
    while (q.size()) {
        pii cur = q.front(); q.pop();
        if (cur == en) continue;
        int r = cur.fi, c = cur.se;
        for (int i=0; i<4; i++) {
            int nr = r+"1102"[i]-'1', nc = c+"0211"[i]-'1';
            if (!A[nr][nc]) continue;
            if (A[nr][nc] == 1) {
                if (dp[nr][nc] > dp[r][c] + 1) {
                    dp[nr][nc] = dp[r][c] + 1;
                    par[nr][nc] = {r,c};
                    q.push({nr,nc});
                }
            }
            else {
                if (dp[nr][nc] > dp[r][c] + k) {
                    dp[nr][nc] = dp[r][c] + k;
                    par[nr][nc] = {r,c};
                    q.push({nr, nc});
                }
            }
        }
    }
    printf("%lld\n", dp[en.fi][en.se]);
    stack <pii> s;
    for (pii p = en; p != st; p = par[p.fi][p.se]) {
        s.push(p);
    }
    int mode = (s.top().fi == st.fi) ? 0 : 1;
    int pr = st.fi, pc = st.se;
    vector <pii> res;
    res.pb(st);
    while (s.size()) {
        int cr = s.top().fi, cc = s.top().se; s.pop();
        if ((cr == pr && mode) || (cc == pc && !mode)) {
            res.pb({pr, pc});
            mode ^= 1;
        }
        pr = cr, pc = cc;
    }
    res.pb(en);
    printf("%d ", res.size());
    for (pii p : res) printf("%d %d ", p.fi, p.se);
    return 0;
}