#pragma GCC optimize("Ofast")
#pragma GCC target("sse,sse2,sse3,ssse3,sse4,popcnt,abm,mmx,avx,tune=native")
#include<bits/stdc++.h>
#define zmrl(x) signed((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define mt make_tuple
#define x first
#define y second
using namespace std;
using pi = pair<int,int>;

const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;
const int mod = 1e9+7;

struct matrix {
    int M[100][100];
    matrix() {
        memset(M, 0, sizeof(M));
    }
    int* operator[](int idx) {
        return M[idx];
    }
    matrix operator*(matrix &m) {
        matrix ret;
        for (int i=0; i<100; i++) {
            for (int j=0; j<100; j++) {
                int &ref = ret[i][j];
                for (int k=0; k<100; k++) {
                    ref += 1LL*M[i][k]*m[k][j]%mod;
                    if (ref >= mod) ref -= mod;
                }
            }
        }
        return ret;
    }
    matrix operator+(matrix &m) {
        matrix ret;
        for (int i=0; i<100; i++) {
            for (int j=0; j<100; j++) {
                ret[i][j] = M[i][j]+m[i][j];
                if (ret[i][j] >= mod) ret[i][j] -= mod;
            }
        }
        return ret;
    }
};

matrix dp[10001];

matrix pw(matrix A, int n) {
    if (n==1) return A;
    if (n<=10000 && dp[n][0][0] != -1) return dp[n];
    matrix P = pw(A, n>>1);
    if (n&1) {
        if (n<=10000) return dp[n] = P*P*A;
        return P*P*A;
    }
    if (n<=10000) return dp[n] = P*P;
    return P*P;
}

matrix pwsum(matrix A, int n) {
    if (n==1) return A;
    matrix B = pwsum(A, n>>1);
    matrix C = pw(A, n>>1);
    if (n&1) {
        matrix D = C*C*A;
        C = B*C;
        return B+C+D;
    }
    C = B*C;
    return B+C;
}

signed main() {
    ios_base::sync_with_stdio(0); cin.tie(0);
    int n,m,k; cin>>n>>m>>k;
    matrix A;
    while (m--) {
        int a,b; cin>>a>>b;
        --a; --b;
        ++A[a][b]; ++A[b][a];
    }
    for (int i=2; i<=10000; i++) dp[i][0][0] = -1;
    A = pwsum(A, k);
    int p,q; cin>>p>>q;
    vector<int> st(p); vector<int> en(q);
    for (auto &i : st) {
        cin>>i;
        --i;
    }
    for (auto &i : en) {
        cin>>i;
        --i;
    }
    int res = 0;
    for (auto &i : st) {
        for (auto &j : en) {
            res += A[i][j];
            if (res >= mod) res -= mod;
        }
    }
    cout<<res<<'\n';
    return 0;
}