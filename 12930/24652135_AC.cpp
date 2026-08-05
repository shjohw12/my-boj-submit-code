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
using pp = pair<int, pii>;

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n; cin>>n;
    char A[20][20];
    int edge[20][20];
    vector<pp> adj[20];
    for (int i=0; i<n; i++) cin>>A[i];
    for (int i=0; i<n; i++) {
        for (int j=0; j<n; j++) {
            if (A[i][j] != '.') {
                edge[i][j] = A[i][j]-'0';
            }
        }
    }
    for (int i=0; i<n; i++) cin>>A[i];
    for (int i=0; i<n; i++) {
        for (int j=0; j<n; j++) {
            if (A[i][j] != '.') {
                adj[i].pb(mp(j, mp(edge[i][j], A[i][j]-'0')));
            }
        }
    }
    int dp[20][200];
    memset(dp, -1, sizeof(dp));
    dp[0][0] = 0;
    priority_queue<pp, vector<pp>, greater<pp> > pq;
    pq.push(mp(0, mp(0,0)));
    while (zmrl(pq)) {
        pp cur = pq.top(); pq.pop();
        int st = cur.se.fi, w = cur.se.se;
        if (cur.fi != dp[st][w]) continue;
        for (auto &nxt : adj[st]) {
            int en = nxt.fi, w1 = nxt.se.fi, w2 = nxt.se.se;
            if (w1+w >= 200) continue;
            if (dp[en][w1+w] == -1 || dp[en][w1+w] > dp[st][w] + w2) {
                pq.push(mp(dp[en][w1+w] = dp[st][w]+w2, mp(en, w1+w)));
            }
        }
    }
    int res = -1;
    for (int i=0; i<200; i++) {
        if (dp[1][i] == -1) continue;
        if (res == -1 || res > i*dp[1][i]) res = i*dp[1][i];
    }
    cout<<res<<'\n';
    return 0;
}