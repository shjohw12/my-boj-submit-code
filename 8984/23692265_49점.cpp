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
        }
    }

    while (zmrl(que)) {
        pii cur = que.front(); que.pop();
        inq[cur.fi][cur.se] = false;
        if (!cur.se) {
            auto it = upper_bound(ahen(upoint), make_pair(make_pair(A[cur.fi].fi, 0LL), 0LL));
            while (it != upoint.end() && it->fi.fi == A[cur.fi].fi && it->fi.se < A[cur.fi].se) {
                int idx = it->se;
                if (dist[idx][2] < dist[cur.fi][cur.se]+L+abs(A[idx].fi-A[idx].se)) {
                    res=max(res, dist[idx][2] = dist[cur.fi][cur.se]+L+abs(A[idx].fi-A[idx].se));
                    if (!inq[idx][2]) {
                        que.push({idx,2});
                        inq[idx][2] = true;
                    }
                }
                ++it;
            }
        }
        else if (cur.se==1) {
            auto it = upper_bound(ahen(upoint), make_pair(make_pair(A[cur.fi].fi, A[cur.fi].se), cur.fi));
            while (it != upoint.end() && it->fi.fi == A[cur.fi].fi) {
                int idx = it->se;
                if (dist[idx][3] < dist[cur.fi][cur.se]+L+abs(A[idx].fi-A[idx].se)) {
                    res=max(res, dist[idx][3] = dist[cur.fi][cur.se]+L+abs(A[idx].fi-A[idx].se));
                    if (!inq[idx][3]) {
                        que.push({idx,3});
                        inq[idx][3] = true;
                    }
                }
                ++it;
            }
        }
        else if (cur.se==2) {
            auto it = upper_bound(ahen(dpoint), make_pair(make_pair(A[cur.fi].se, 0LL), 0LL));
            while (it != dpoint.end() && it->fi.fi == A[cur.fi].se && it->fi.se < A[cur.fi].fi) {
                int idx = it->se;
                if (dist[idx][0] < dist[cur.fi][cur.se]+L+abs(A[idx].fi-A[idx].se)) {
                    res=max(res, dist[idx][0] = dist[cur.fi][cur.se]+L+abs(A[idx].fi-A[idx].se));
                    if (!inq[idx][0]) {
                        que.push({idx,0});
                        inq[idx][0] = true;
                    }
                }
                ++it;
            }
        }
        else {
            auto it = upper_bound(ahen(dpoint), make_pair(make_pair(A[cur.fi].se, A[cur.fi].fi), cur.fi));
            while (it != dpoint.end() && it->fi.fi == A[cur.fi].se) {
                int idx = it->se;
                if (dist[idx][1] < dist[cur.fi][cur.se]+L+abs(A[idx].fi-A[idx].se)) {
                    res=max(res, dist[idx][1] = dist[cur.fi][cur.se]+L+abs(A[idx].fi-A[idx].se));
                    if (!inq[idx][1]) {
                        que.push({idx,1});
                        inq[idx][1] = true;
                    }
                }
                ++it;
            }
        }
    }

    cout << res << '\n';

    return 0;
}