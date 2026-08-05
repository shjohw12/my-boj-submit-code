#pragma GCC optimize("Ofast,unroll-loops")
#pragma GCC target("sse,sse2,sse3,ssse3,sse4,popcnt,abm,mmx,avx,avx2,fma")
#include<bits/stdc++.h>
// input
#include<sys/stat.h>
#include<sys/mman.h>
// output
#include<unistd.h>
// #define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;


const int mod = int(1e6) + 3;

int A[1001001];

int K, r;


using cpx = complex<double>;
const double PI = M_PI;
const uint8_t lut[] = { 0,128,64,192,32,160,96,224,16,144,80,208,48,176,112,240,8,136,72,200,40,168,104,232,24,152,88,216,56,184,120,248,4,132,68,196,36,164,100,228,20,148,84,212,52,180,116,244,12,140,76,204,44,172,108,236,28,156,92,220,60,188,124,252,2,130,66,194,34,162,98,226,18,146,82,210,50,178,114,242,10,138,74,202,42,170,106,234,26,154,90,218,58,186,122,250,6,134,70,198,38,166,102,230,22,150,86,214,54,182,118,246,14,142,78,206,46,174,110,238,30,158,94,222,62,190,126,254,1,129,65,193,33,161,97,225,17,145,81,209,49,177,113,241,9,137,73,201,41,169,105,233,25,153,89,217,57,185,121,249,5,133,69,197,37,165,101,229,21,149,85,213,53,181,117,245,13,141,77,205,45,173,109,237,29,157,93,221,61,189,125,253,3,131,67,195,35,163,99,227,19,147,83,211,51,179,115,243,11,139,75,203,43,171,107,235,27,155,91,219,59,187,123,251,7,135,71,199,39,167,103,231,23,151,87,215,55,183,119,247,15,143,79,207,47,175,111,239,31,159,95,223,63,191,127,255 };

const char dgt[] = "00010203040506070809101112131415161718192021222324252627282930313233343536373839404142434445464748495051525354555657585960616263646566676869707172737475767778798081828384858687888990919293949596979899";
const int BUF_SZ = 1 << 20;
char writebuf[BUF_SZ];
char *INPUT, *OUTPUT = writebuf;

inline void get(int &n) {
    n = 0;

    bool flag = 0;
    if (*INPUT == '-') {
        flag = 1;
        ++INPUT;
    }

    for (char i = *INPUT++; i & 16; n = (n << 1) + (n << 3) + (i & 15), i = *INPUT++);

    if (flag) {
        n = -n;
    }
}

inline void put(int n) {
    int sz = OUTPUT - writebuf;
    if (BUF_SZ - sz < 25) {
        write(1, writebuf, sz);
        OUTPUT = writebuf;
    }

    if (n == 0) {
        *OUTPUT++ = '0';
        return;
    }

    if (n < 0) {
        *OUTPUT++ = '-';
        n = -n;
    }

    char *tmp = OUTPUT;

    for (int i; n > 99; n /= 100) {
        i = (n % 100) << 1;
        *OUTPUT++ = dgt[i | 1];
        *OUTPUT++ = dgt[i];
    }

    if (n > 9) {
        n <<= 1;
        *OUTPUT++ = dgt[n | 1];
        *OUTPUT++ = dgt[n];
    }
    else if (n) {
        *OUTPUT++ = n | 48;
    }

    reverse(tmp, OUTPUT);
}

// for (int i = 0; i < 256; i++) {
//     int j = 0;
//     for (int k = 0; k < 8; k++) {
//         j |= ((i >> k) & 1) << (7 - k);
//     }
//     lut[i] = j;
// }

void fft(vector<cpx> &v, bool inv) {
    int n = sz(v);

    for (int i = 1, sh = 24 - __lg(n); i < n - 1; i++) {
        int j = ((lut[i & 0xff] << 16) | (lut[(i >> 8) & 0xff] << 8) | (lut[(i >> 16) & 0xff])) >> sh;
        if (i < j) swap(v[i], v[j]);
    }

    for (int len = 2; len <= n; len <<= 1) {
        double ang = 2 * (inv ? PI : -PI) / len;
        cpx wlen(cos(ang), sin(ang));
        for (int i = 0; i < n; i += len) {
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
        for (auto &i : v) {
            i /= n;
        }
    }
}

vector<int> operator*(vector<int> &a, vector<int> &b) {
    vector<cpx> fa(all(a)), fb(all(b));

    int n = max(sz(a), sz(b));

    n = 1 << (1 + __lg(n) + !!(n & (n - 1)));

    fa.resize(n); fft(fa, 0);
    fb.resize(n); fft(fb, 0);

    for (int i = 0; i < n; i++) {
        fa[i] *= fb[i];
    }

    fft(fa, 1);

    vector<int> ret(n);
    for (int i = 0; i < n; i++) {
        ret[i] = ll(round(fa[i].real())) % mod;
    }

    return ret;
}


void add(int &a, int b) {
    a += b;
    if (a >= mod) {
        a -= mod;
    }
    if (a < 0) {
        a += mod;
    }
}

using Z = array<vector<int>, 10>;

Z solve(int le, int ri) {
    if (le == ri) {
        Z ret;
        for (int i = 0; i < 10; i++) {
            ret[i].resize(K + 1);
        }
        ret[0][0] = ret[A[le]][1] = 1;
        return ret;
    }

    int mid = (le + ri) / 2;
    Z lret = solve(le, mid);
    Z rret = solve(mid + 1, ri);

    Z ret;
    for (int i = 0; i < 10; i++) {
        ret[i].resize(K + 1);
    }

    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            int k = i + j;
            if (k >= 10) {
                k -= 10;
            }
            vector<int> m = lret[i] * rret[j];
            for (int l = 0; l <= K; l++) {
                add(ret[k][l], m[l]);
            }
        }
    }


    return ret;
}



signed main() {
    struct stat stt; fstat(0, &stt);
    INPUT = (char *)mmap(0, stt.st_size, PROT_READ, MAP_SHARED, 0, 0);


    int n; get(n); get(K); get(r);

    for (int i = 1; i <= n; i++) {
        get(A[i]);
        A[i] %= r;
    }

    int res = 0;

    Z ret = solve(1, n);

    for (int i = 0; i < 10; i++) {
        if (i % r == 0) {
            add(res, ret[i][K]);
        }
    }

    put(res); *OUTPUT++ = '\n';
    write(1, writebuf, OUTPUT - writebuf);


    return 0;
}