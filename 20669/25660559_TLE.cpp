#pragma GCC optimize("Ofast")
#pragma GCC optimize("unroll-loops")
#pragma GCC target("sse,sse2,sse3,ssse3,sse4,popcnt,abm,mmx,avx,tune=native")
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
    matrix operator+ (matrix m) {
        matrix ret(row, col);
        for (int i=0; i<row; i++) {
            for (int j=0; j<col; j++) {
                ret.M[i][j] = (M[i][j] + m.M[i][j])%mod;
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

matrix pwsum(matrix A, int n) {
    if (n==1) return A;
    matrix B = pwsum(A, n>>1);
    matrix C = pw(A, n>>1);
    if (n&1) return B+(B*C)+pw(A,n);
    return B+(B*C);
}

signed main() {
    ios_base::sync_with_stdio(0); cin.tie(0);
    int n,m,k; cin>>n>>m>>k;
    matrix A(n, n);
    while (m--) {
        int a,b; cin>>a>>b;
        --a; --b;
        ++A.M[a][b]; ++A.M[b][a];
    }
    int p,q; cin>>p>>q;
    vector<int> st,en;
    while (p--) {
        int a; cin>>a; st.pb(a-1);
    }
    while (q--) {
        int a; cin>>a; en.pb(a-1);
    }
    A = pwsum(A, k);
    int res = 0;
    for (auto &i : st) {
        for (auto &j : en) {
            res = (res + A.M[i][j])%mod;
        }
    }
    cout<<res<<'\n';
    return 0;
}