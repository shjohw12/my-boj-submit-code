#include<bits/stdc++.h>
#define int long long
#define zmrl(x) signed((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define mt make_tuple
#define fi first
#define se second
using namespace std;
using pi = pair<int,int>;

const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;
const int mod = 1e9+7;

struct matrix {
    int row, col;
    vector<vector<int> > M;
    matrix(int row, int col) {
        this->row = row;
        this->col = col;
        M.resize(row);
        for (int i=0; i<row; i++) M[i].resize(col);
        // for (int i=0; i<row; i++) {
            // M.[i][j] = 1;
        // }
    }
    matrix operator* (matrix &m) {
        matrix ret(row, m.col);
        for (int i=0; i<row; i++) {
            for (int j=0; j<m.col; j++) {
                int &ref = ret.M[i][j];
                for (int k=0; k<m.row; k++) {
                    ref = (ref + M[i][k]*m.M[k][j])%mod;
                }
            }
        }
        return ret;
    }
};

matrix pw(matrix A, int n) {
    if (n==1) return A;
    matrix P = pw(A, n>>1);
    if (n&1) return P*P*A;
    return P*P;
}

signed main() {
    ios_base::sync_with_stdio(0); cin.tie(0);
    int k,n; cin>>k>>n;
    if (n==1) {
        cout<<1<<'\n';
        return 0;
    }
    matrix A(k+2, k+2);
    for (int i=0; i<k+2; i++) {
        for (int j=0; j<=i; j++) A.M[i][j] = 1;
    }
    A = pw(A, n-1);
    matrix B(k+2, 1);
    for (int i=0; i<k+2; i++) B.M[i][0] = 1;
    B = A*B;
    cout<<B.M[k+1][0]<<'\n';
    return 0;
}