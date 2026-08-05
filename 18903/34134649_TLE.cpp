#include<bits/stdc++.h>
// #define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;


const int mod = int(1e6) + 3;

using cpx = complex<double>;
const double PI = M_PI;


int A[1001001];
int res[10][4100];
int mul[4100];
cpx fa[8200];
cpx fb[8200];


int K, r;


void fft(cpx *v, bool inv) {

    for (int i = 1, j = 0; i < 8192; i++) {
        int bit = 8192 >> 1;
        for (; j >= bit; bit >>= 1) j -= bit;
        j += bit;
        if (i < j) swap(v[i], v[j]);
    }

    for (int len = 2; len <= 8192; len <<= 1) {
        double ang = 2 * (inv ? PI : -PI) / len;
        cpx wlen(cos(ang), sin(ang));
        for (int i = 0; i < 8192; i += len) {
            cpx w(1);
            for (int j = 0; j < len >> 1; j++) {
                int x = i | j;
                int y = x | (len >> 1);
                cpx even = v[x], odd = v[y] * w;
                v[x] = even + odd;
                v[y] = even - odd;
                w *= wlen;
            }
        }
    }

    if (inv) {
        for (int i = 0; i < 8192; i++) {
            v[i] /= 8192;
        }
    }
}

void multiply(int *a, int *b) {
    for (int i = 0; i <= K; i++) {
        fa[i] = cpx(a[i]);
        fb[i] = cpx(b[i]);
    }
    for (int i = K + 1; i < 8192; i++) {
        fa[i] = cpx(0);
        fb[i] = cpx(0);
    }

    fft(fa, 0);
    fft(fb, 0);

    for (int i = 0; i < 8192; i++) {
        fa[i] *= fb[i];
    }

    fft(fa, 1);

    for (int i = 0; i <= K; i++) {
        mul[i] = ll(round(fa[i].real())) % mod;
    }
}


void add(int &x, int y) {
    x += y;
    if (x >= mod) {
        x -= mod;
    }
    if (x < 0) {
        x += mod;
    }
}

void solve(int le, int ri) {
    if (le == ri) {
        memset(res, 0, sizeof(res));
        res[0][0] = res[A[le]][1] = 1;
        return;
    }

    int mid = (le + ri) / 2;
    solve(le, mid);

    int lret[10][4100];
    memcpy(lret, res, sizeof(res));

    solve(mid + 1, ri);

    int rret[10][4100];
    memcpy(rret, res, sizeof(res));

    memset(res, 0, sizeof(res));

    for (int i = 0; i < r; i++) {
        for (int j = 0; j < r; j++) {
            int ii = i + j;
            if (ii >= r) {
                ii -= r;
            }

            multiply(lret[i], rret[j]);

            for (int l = 0; l <= K; l++) {
                add(res[ii][l], mul[l]);
            }
        }
    }
}



signed main() {
    ios::sync_with_stdio(0); cin.tie(0);


    int n; cin >> n >> K >> r;

    for (int i = 1; i <= n; i++) {
        cin >> A[i];
        A[i] %= r;
    }

    solve(1, n);

    cout << res[0][K] << '\n';

    return 0;
}