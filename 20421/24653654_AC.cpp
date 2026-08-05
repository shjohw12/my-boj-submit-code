#pragma comment(linker, "/stack:200000000")
#pragma GCC optimize("O3")
#pragma GCC optimize("Ofast")
#pragma GCC optimize("unroll-loops")
#pragma GCC target("sse,sse2,sse3,ssse3,sse4,popcnt,abm,mmx,avx,tune=native")
#include<bits/stdc++.h>
#define zmrl(x) signed((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define fi first
#define se second
using namespace std;
using pii = pair<int,int>;
using pp = pair<int, pii>;
const int dx[] = {-1, 0, 1, 0};
const int dy[] = {0, -1, 0, 1};

int c2i(char c) {
    if (c=='U') return 0;
    if (c=='L') return 1;
    if (c=='D') return 2;
    return 3;
}

short dp[22525][1515];
bool inq[22525][1515];

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n,m,k; cin>>n>>m>>k;
    char A[155][155];
    for (int i=0; i<n; i++) cin>>A[i];
    vector<pp> adj[22525];
    for (int i=0; i<n; i++) {
        for (int j=0; j<m; j++) {
            if (i==n-1 && j==m-1) break;
            for (int it=0; it<4; it++) {
                int d = (c2i(A[i][j])+it)%4;
                int ii = i+dx[d], jj = j+dy[d];
                if (ii < 0 || ii >= n || jj < 0 || jj >= m) continue;
                adj[i*m+j].pb(mp(ii*m+jj, mp(it, 0)));
                if (!it) continue;
                adj[i*m+j].pb(mp(ii*m+jj, mp(0, 4-it)));
            }
        }
    }
    memset(dp, -1, sizeof(dp));
    dp[0][0] = 0;
    queue<pii> q;
    q.push(mp(0, 0));
    while (zmrl(q)) {
        pii cur = q.front(); q.pop();
        int idx = cur.fi, l = cur.se;
        inq[idx][l] = false;
        for (auto &nxt : adj[idx]) {
            int L = nxt.se.fi, R = nxt.se.se;
            if (l+L > k) continue;
            if (dp[nxt.fi][l+L] == -1 || dp[nxt.fi][l+L] > dp[idx][l] + R) {
                dp[nxt.fi][l+L] = dp[idx][l] + R;
                if (!inq[nxt.fi][l+L]) {
                    inq[nxt.fi][l+L] = true;
                    q.push(mp(nxt.fi, l+L));
                }
            }
        }
    }
    for (int i=0; i<=k; i++) {
        if (dp[n*m-1][i] == -1) continue;
        if (dp[n*m-1][i] <= k) {
            cout<<"Yes\n";
            return 0;
        }
    }
    cout<<"No\n";
    return 0;
}