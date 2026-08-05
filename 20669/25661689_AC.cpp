#pragma GCC optimize("Ofast")
#pragma GCC optimize("unroll-loops")
#pragma GCC target("sse,sse2,sse3,ssse3,sse4,popcnt,abm,mmx,avx,tune=native")
#include<bits/stdc++.h>
#define zmrl(x) signed((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define mt make_tuple
#define fi first
#define se second
using namespace std;
using pi = pair<int,int>;

const int mod = 1e9+7;

struct matrix {
    int M[100][100];
    matrix() {
        memset(M, 0, sizeof(M));
    }
    matrix operator* (const matrix &m) {
        matrix ret;
        for (int i=0; i<100; i++) {
            for (int j=0; j<100; j++) {
                int &ref = ret.M[i][j];
                for (int k=0; k<100; k++) {
                    ref = (ref + 1LL*M[i][k]*m.M[k][j])%mod;
                }
            }
        }
        return ret;
    }
    matrix operator+ (const matrix &m) {
        matrix ret;
        for (int i=0; i<100; i++) {
            for (int j=0; j<100; j++) {
                ret.M[i][j] = (M[i][j] + m.M[i][j])%mod;
            }
        }
        return ret;
    }
};

matrix dp[11001];

matrix pw(matrix A, int n) {
    if (n==1) return A;
    if (n<=11000 && dp[n].M[0][0] != -1) return dp[n];
    matrix P = pw(A, n>>1);
    if (n&1) {
        if (n<=11000) return dp[n] = P*P*A;
        return P*P*A;
    }
    if (n<=11000) return dp[n] = P*P;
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
        ++A.M[a][b]; ++A.M[b][a];
    }
    for (int i=2; i<=11000; i++) dp[i].M[0][0] = -1;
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