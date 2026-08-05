#pragma GCC optimize("Ofast,unroll-loops")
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
const uint8_t lut[] = { 0,128,64,192,32,160,96,224,16,144,80,208,48,176,112,240,8,136,72,200,40,168,104,232,24,152,88,216,56,184,120,248,4,132,68,196,36,164,100,228,20,148,84,212,52,180,116,244,12,140,76,204,44,172,108,236,28,156,92,220,60,188,124,252,2,130,66,194,34,162,98,226,18,146,82,210,50,178,114,242,10,138,74,202,42,170,106,234,26,154,90,218,58,186,122,250,6,134,70,198,38,166,102,230,22,150,86,214,54,182,118,246,14,142,78,206,46,174,110,238,30,158,94,222,62,190,126,254,1,129,65,193,33,161,97,225,17,145,81,209,49,177,113,241,9,137,73,201,41,169,105,233,25,153,89,217,57,185,121,249,5,133,69,197,37,165,101,229,21,149,85,213,53,181,117,245,13,141,77,205,45,173,109,237,29,157,93,221,61,189,125,253,3,131,67,195,35,163,99,227,19,147,83,211,51,179,115,243,11,139,75,203,43,171,107,235,27,155,91,219,59,187,123,251,7,135,71,199,39,167,103,231,23,151,87,215,55,183,119,247,15,143,79,207,47,175,111,239,31,159,95,223,63,191,127,255 };


int A[1001001];
int res[10][4100];
int mul[4100];
cpx fa[8200];
cpx fb[8200];


int K, r;


void fft(cpx *v, bool inv) {

    for (int i = 1, sh = 11; i < 8192; i++) {
        int j = ((lut[i & 0xff] << 16) | (lut[(i >> 8) & 0xff] << 8) | (lut[(i >> 16) & 0xff])) >> sh;
        if (i < j) {
            swap(v[i], v[j]);
        }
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
    copy(&res[0][0], &res[0][0] + 10 * 4100, &lret[0][0]);

    solve(mid + 1, ri);

    int rret[10][4100];
    copy(&res[0][0], &res[0][0] + 10 * 4100, &rret[0][0]);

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