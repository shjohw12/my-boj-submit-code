#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;


const int mod = int(1e9) + 7;


void add(int &x, int y) {
    x += y;
    if (x >= mod) {
        x -= mod;
    }
    if (x < 0) {
        x += mod;
    }
}

struct Matrix {
    vector<vector<int>> A;
    Matrix(int x, int y) : A(x, vector<int>(y)) {}

    vector<int> &operator[](int i) {
        return A[i];
    }

    Matrix operator+(Matrix &B) {
        Matrix ret(sz(A), sz(A));
        for (int i = 0; i < sz(A); i++) {
            for (int j = 0; j < sz(A); j++) {
                add(ret[i][j], A[i][j] + B[i][j]);
            }
        }
        return ret;
    }

    void operator+=(Matrix &B) {
        for (int i = 0; i < sz(A); i++) {
            for (int j = 0; j < sz(A); j++) {
                add(A[i][j], B[i][j]);
            }
        }
    }

    Matrix operator*(Matrix &B) {
        Matrix ret(sz(A), sz(A));
        for (int i = 0; i < sz(A); i++) {
            for (int k = 0; k < sz(A); k++) {
                ll t = A[i][k];
                for (int j = 0; j < sz(A); j++) {
                    add(ret[i][j], t * B[k][j] % mod);
                }
            }
        }
        return ret;
    }

    void POW(int b) {
        Matrix &a = *this;
        Matrix ret(sz(A), sz(A));
        for (int i = 0; i < sz(A); i++) {
            ret[i][i] = 1;
        }
        for (; b; b >>= 1, a = a * a) {
            if (b & 1) {
                ret = ret * a;
            }
        }
        swap(a, ret);
    }
};


const int M[][4] = { {0,1,1,1} ,{0,1,1,2} ,{0,1,1,2} ,{0,1,1,3} };


signed main() {
    ios::sync_with_stdio(0); cin.tie(0);




    int TC; cin >> TC;
    while (TC--) {
        int n; cin >> n;
        Matrix mat(4, 4);
        for (int i = 0; i < 4; i++) {
            for (int j = 0; j < 4; j++) {
                mat[i][j] = M[i][j];
            }
        }
        mat.POW(n + 1);
        cout << mat[0][3] << '\n';
    }





    return 0;
}