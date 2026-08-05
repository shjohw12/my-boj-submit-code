#include<bits/stdc++.h>
using namespace std;
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;




signed main() {
    ios::sync_with_stdio(0); cin.tie(0);


    int n,M; cin>>n>>M;

    vector<vector<int>> A(n+5, vector<int>(n+5));
    vector<int> v(M+5);
    for (int i=1; i<=M; i++) cin>>v[i];

    for (int i=1; i<=n; i++) {
        for (int j=1; j<=n; j++) cin>>A[i][j];
    }

    vector<int> dist(n+5);

    for (int x=0; x<M; x++) {

        auto dist_nxt = dist;

        for (int i=1; i<=n; i++) {
            for (int j=1; j<=n; j++) {
                dist[j] = min(dist[j], dist[i] + A[i][j]);
            }
        }

        for (int i=1; i<=n; i++) {
            dist_nxt[i] = dist_nxt[v[x+1]] + A[v[x+1]][i];
        }

        swap(dist, dist_nxt);
    }

    cout<<dist[v[M]]<<'\n';


    return 0;
}