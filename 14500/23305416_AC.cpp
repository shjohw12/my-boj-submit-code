#include<iostream>
#include<vector>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;


signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n,m; cin>>n>>m;
    vector<vector<int> > A(n+5, vector<int>(m+5, -10000));
    int res = 0;
    for (int i=1; i<=n; i++) {
        for (int j=1; j<=m; j++) cin>>A[i][j];
    }
    for (int i=1; i<=n; i++) {
        for (int j=1; j<=m; j++) {
            res = max(res, A[i][j]+A[i][j+1]+A[i][j+2]+A[i][j+3]);
            res = max(res, A[i][j]+A[i+1][j]+A[i+2][j]+A[i+3][j]);
            res = max(res, A[i][j]+A[i+1][j]+A[i][j+1]+A[i+1][j+1]);
            res = max(res, A[i][j]+A[i+1][j]+A[i+2][j]+A[i+2][j+1]);
            res = max(res, A[i][j]+A[i+1][j]+A[i+2][j]+A[i+2][j-1]);
            res = max(res, A[i][j]+A[i+1][j]+A[i+2][j]+A[i][j+1]);
            res = max(res, A[i][j]+A[i+1][j]+A[i+2][j]+A[i][j-1]);
            res = max(res, A[i][j]+A[i][j+1]+A[i][j+2]+A[i+1][j]);
            res = max(res, A[i][j]+A[i][j+1]+A[i][j+2]+A[i+1][j+2]);
            res = max(res, A[i][j]+A[i][j+1]+A[i][j+2]+A[i-1][j]);
            res = max(res, A[i][j]+A[i][j+1]+A[i][j+2]+A[i-1][j+2]);
            res = max(res, A[i][j]+A[i+1][j]+A[i+1][j+1]+A[i+2][j+1]);
            res = max(res, A[i][j]+A[i+1][j]+A[i+1][j-1]+A[i+2][j-1]);
            res = max(res, A[i][j]+A[i][j+1]+A[i+1][j+1]+A[i+1][j+2]);
            res = max(res, A[i][j]+A[i][j+1]+A[i-1][j+1]+A[i-1][j+2]);
            res = max(res, A[i][j]+A[i][j+1]+A[i-1][j+1]+A[i+1][j+1]);
            res = max(res, A[i][j]+A[i+1][j]+A[i+2][j]+A[i+1][j+1]);
            res = max(res, A[i][j]+A[i+1][j-1]+A[i+1][j]+A[i+1][j+1]);
            res = max(res, A[i][j]+A[i][j+1]+A[i][j+2]+A[i+1][j+1]);
        }
    }
    cout << res << '\n';
    return 0;
}