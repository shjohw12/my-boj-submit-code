#include<bits/stdc++.h>
#define zmrl(x) int((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define fi first
#define se second
using namespace std;
using pii = pair<int,int>;
const int inf = 1e9;

int dist[505][505];
int res[505][505];
pii V[505];
int T[505];

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n,m,q; cin>>n>>m>>q;
    memset(dist, 0x3f, sizeof(dist));
    memset(res, 0x3f, sizeof(res));
    for (int i=1; i<=n; i++) {
        cin>>V[i].fi;
        V[i].se=i;
        T[i]=V[i].fi;
        dist[i][i] = 0;
        res[i][i] = V[i].fi;
    }
    sort(V+1, V+n+1);
    while (m--) {
        int a,b,c; cin>>a>>b>>c;
        if (a>b) swap(a,b);
        dist[a][b] = c;
        res[a][b] = c + max(V[a].fi, V[b].fi);
    }
    for (int k=1; k<=n; k++) {
        for (int i=1; i<n; i++) {
            for (int j=i+1; j<=n; j++) {
                dist[i][j] = min(dist[i][j],
                dist[min(i, V[k].se)][max(i, V[k].se)] + dist[min(j, V[k].se)][max(j, V[k].se)]);
                res[i][j] = min(res[i][j],
                dist[min(i, V[k].se)][max(i, V[k].se)] + dist[min(j, V[k].se)][max(j, V[k].se)] + max(T[V[k].se], max(T[i], T[j])));
            }
        }
    }
    while (q--) {
        int a,b; cin>>a>>b;
        if (a>b) swap(a,b);
        cout<<(res[a][b]==0x3f3f3f3f?-1:res[a][b])<<'\n';
    }
    return 0;
}