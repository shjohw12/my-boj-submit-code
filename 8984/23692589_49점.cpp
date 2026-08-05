#include<bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;
using pp = pair<pii, int>;

vector<pii> adj[100100][4];

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n,L; cin>>n>>L;
    pii A[100100];
    vector<pp> upoint, dpoint;
    for (int i=1; i<=n; i++) {
        cin>>A[i].fi>>A[i].se;
        upoint.pb({{A[i].fi, A[i].se}, i});
        dpoint.pb({{A[i].se, A[i].fi}, i});
    }
    sort(ahen(upoint)); sort(ahen(dpoint));

    queue<pii> que;

    int res = 0;

    int dist[100100][4];
    bool inq[100100][4];



    for (int i=1; i<=n; i++) {
        for (int j=0; j<4; j++) {
            que.push({i,j});
            res = max(res, dist[i][j]=L+abs(A[i].fi-A[i].se));
            inq[i][j] = true;
            if (!j) {
                auto it = upper_bound(ahen(upoint), make_pair(make_pair(A[i].fi, 0LL), 0LL));
                while (it!=upoint.end() && it->fi.fi==A[i].fi && it->fi.se < A[i].se) {
                    adj[i][j].pb({it->se,2});
                    ++it;
                }
            }
            else if (j==1) {
                auto it = upper_bound(ahen(upoint), make_pair(make_pair(A[i].fi, A[i].se), i));
                while (it!=upoint.end() && it->fi.fi==A[i].fi) {
                    adj[i][j].pb({it->se,3});
                    ++it;
                }
            }
            else if (j==2) {
                auto it = upper_bound(ahen(dpoint), make_pair(make_pair(A[i].fi, 0LL), 0LL));
                while (it!=upoint.end() && it->fi.fi==A[i].se && it->fi.se < A[i].fi) {
                    adj[i][j].pb({it->se,0});
                    ++it;
                }
            }
            else {
                auto it = upper_bound(ahen(dpoint), make_pair(make_pair(A[i].se, A[i].fi), i));
                while (it!=upoint.end() && it->fi.fi==A[i].se) {
                    adj[i][j].pb({it->se,1});
                    ++it;
                }
            }
        }
    }

    while (zmrl(que)) {
        pii cur = que.front(); que.pop();
        inq[cur.fi][cur.se] = false;
        for (auto &nxt : adj[cur.fi][cur.se]) {
            if (dist[nxt.fi][nxt.se] < dist[cur.fi][cur.se]+L+abs(A[nxt.fi].fi-A[nxt.fi].se)) {
                res=max(res, dist[nxt.fi][nxt.se]=dist[cur.fi][cur.se]+L+abs(A[nxt.fi].fi-A[nxt.fi].se));
                if (!inq[nxt.fi][nxt.se]) {
                    que.push({nxt.fi,nxt.se});
                    inq[nxt.fi][nxt.se] = true;
                }
            }
        }
    }

    cout << res << '\n';

    return 0;
}