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
const int mod = 1e9+7;
const int A[][8] = {
    {0,1,1,0,0,0,0,0},
    {1,0,1,1,0,0,0,0},
    {1,1,0,1,1,0,0,0},
    {0,1,1,0,1,1,0,0},
    {0,0,1,1,0,1,0,1},
    {0,0,0,1,1,0,1,0},
    {0,0,0,0,0,1,0,1},
    {0,0,0,0,1,0,1,0}
};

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
                    ref = (ref + M[i][k]*m.M[k][j])%mod;
                }
            }
        }
        return ret;
    }
};

matrix pw(matrix a, int n) {
    if (n==1) return a;
    matrix p = pw(a, n>>1);
    if (n&1) return p*p*a;
    return p*p;
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n; cin>>n;
    matrix a(8,8);
    for (int i=0; i<8; i++) {
        for (int j=0; j<8; j++) {
            a.M[i][j] = A[i][j];
        }
    }
    cout<<pw(a, n).M[0][0]<<'\n';
    return 0;
}