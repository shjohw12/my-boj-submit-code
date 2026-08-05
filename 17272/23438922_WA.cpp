#include<bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;
const int mod = 1e9+7;

struct matrix {
    int row, col;
    vector<vector<int> > M;
    matrix(int row, int col) {
        this->row = row;
        this->col = col;
        M.resize(row);
        for (int i=0; i<row; i++) M[i].resize(col, 0);
    }
    matrix operator* (matrix m) {
        matrix ret(row, m.col);
        for (int i=0; i<row; i++) {
            for (int j=0; j<m.col; j++) {
                int &ref = ret.M[i][j];
                for (int k=0; k<m.row; k++) {
                    ref = (ref + M[i][k]*m.M[k][j]%mod)%mod;
                }
            }
        }
        return ret;
    }
};

matrix f(int n, matrix A) {
    if (n==1) return A;
    matrix tmp = f(n/2, A);
    if (n&1) return tmp*tmp*f(1, A);
    return tmp*tmp;
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n,m; cin>>n>>m;
    if (m>n) {
        cout<<n<<'\n';
        return 0;
    }
    if (m==n) {
        cout<<n+1<<'\n';
        return 0;
    }
    matrix A(m, m);
    A.M[0][0] = A.M[0][m-1] = 1;
    for (int i=1; i<m; i++) {
        A.M[i][i-1] = 1;
    }
    A = f(n-m, A);
    int res = A.M[0][0]*2%mod;
    for (int i=1; i<m; i++) {
        res = (res+A.M[0][i])%mod;
    }
    cout << res << '\n';
    return 0;
}