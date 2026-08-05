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

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n,m; cin>>n>>m;
    int dist[105][105];
    memset(dist, 0x3f, sizeof(dist));
    while (m--) {
        int a,b; cin>>a>>b;
        dist[a][b] = dist[b][a] = 1;
    }
    for (int k=1; k<=n; k++) {
        for (int i=1; i<=n; i++) {
            for (int j=1; j<=n; j++) {
                if (dist[i][j] > dist[i][k]+dist[k][j]) {
                    dist[i][j] = dist[i][k]+dist[k][j];
                }
            }
        }
    }
    for (int i=1; i<n; i++) {
        for (int j=i+1; j<=n; j++) {
            if (dist[i][j] > 6) {
                cout<<"Big World!"<<'\n';
                return 0;
            }
        }
    }
    cout<<"Small World!"<<'\n';
    return 0;
}