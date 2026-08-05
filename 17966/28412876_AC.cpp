#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
#define pb push_back
#define x first
#define y second
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

vector<int> adj[1010];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n; cin>>n;
    for (int tt=n*(n-1)/2; tt; tt--) {
        int a,b,w; cin>>a>>b>>w;
        adj[a].pb(w);
        adj[b].pb(w);
    }
    int res = 0;
    for (int i=1; i<=n; i++) {
        sort(all(adj[i]));
        for (int j=1; j<sz(adj[i]); j+=2) {
            res += adj[i][j];
        }
    }
    cout<<res<<'\n';

    return 0;
}