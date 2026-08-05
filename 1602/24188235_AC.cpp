#include<bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define fi first
#define se second
using namespace std;
using pii = pair<int,int>;
const int inf = 1e9;

int dist[505][505];
int upd[505][505];
pii V[505];
int T[505];

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n,m,q; cin>>n>>m>>q;
    memset(dist, 0x3f, sizeof(dist));
    for (int i=1; i<=n; i++) {
        cin>>V[i].fi;
        V[i].se=i;
        T[i]=V[i].fi;
        dist[i][i] = 0;
    }
    sort(V+1, V+n+1);
    while (m--) {
        int a,b,c; cin>>a>>b>>c;
        dist[a][b] = dist[b][a] = c;
    }
    pii query[40040];
    vector<int> res(q+5, inf);
    for (int i=1; i<=q; i++) {
        cin>>query[i].fi>>query[i].se;
        if (query[i].fi>query[i].se) swap(query[i].fi, query[i].se);
    }
    for (int k=1; k<=n; k++) {
        for (int i=1; i<n; i++) {
            for (int j=i+1; j<=n; j++) {
                if (dist[i][j] > dist[min(i, V[k].se)][max(i, V[k].se)] + dist[min(j, V[k].se)][max(j, V[k].se)]) {
                    dist[i][j] = dist[min(i, V[k].se)][max(i, V[k].se)] + dist[min(j, V[k].se)][max(j, V[k].se)];
                    upd[i][j] = k;
                }
            }
        }
        for (int i=1; i<=q; i++) {
            int a = query[i].fi, b = query[i].se;
            res[i] = min(res[i], dist[a][b] + max(T[V[upd[a][b]].se], max(T[a], T[b])));
        }
    }
    for (int i=1; i<=q; i++) {
        cout<<(res[i]==inf?-1:res[i])<<'\n';
    }
    return 0;
}