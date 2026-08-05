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
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

int dist[255][255];
int rdist[255][255];

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n,m; cin>>n>>m;
    memset(dist, 0x3f, sizeof(dist));
    memset(rdist, 0x3f, sizeof(rdist));
    while (m--) {
        int a,b,c; cin>>a>>b>>c;
        if (c==1) {
            dist[a][b] = dist[b][a] = rdist[a][b] = rdist[b][a] = 0;
        }
        else {
            dist[a][b] = rdist[a][b] = 0;
            rdist[b][a] = 1;
        }
    }
    for (int k=1; k<=n; k++) {
        for (int i=1; i<=n; i++) {
            for (int j=1; j<=n; j++) {
                if (dist[i][j] > dist[i][k]+dist[k][j]) {
                    dist[i][j]=dist[i][k]+dist[k][j];
                }
                if (rdist[i][j] > rdist[i][k]+rdist[k][j]) {
                    rdist[i][j]=rdist[i][k]+rdist[k][j];
                }
            }
        }
    }
    cin>>m;
    while (m--) {
        int a,b; cin>>a>>b;
        if (a==b || dist[a][b] != inf) cout<<0<<'\n';
        else cout<<rdist[a][b]<<'\n';
    }
    return 0;
}