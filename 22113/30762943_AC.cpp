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
    vector<int> v(M);
    for (auto &i : v) cin>>i;

    vector<vector<int>> A(n+5, vector<int>(n+5));

    for (int i=1; i<=n; i++) {
        for (int j=1; j<=n; j++) cin>>A[i][j];
    }

    int res = 0;

    for (int i=1; i<M; i++) {
        res += A[v[i-1]][v[i]];
    }

    cout<<res<<'\n';


    return 0;
}