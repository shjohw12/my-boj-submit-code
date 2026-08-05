#include<bits/stdc++.h>
// input
#include<sys/stat.h>
#include<sys/mman.h>
// output
#include<unistd.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;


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


int eea(int a, int b, int &x, int &y) {
    if (b == 0) {
        x = 1, y = 0;
        return a;
    }
    int q = a / b;
    int ret = eea(b, a - b * q, x, y);
    y = x - (x = y) * q;
    return ret;
}

// ax == b (mod n) (0 <= b < n)
// cx == d (mod m) (0 <= d < m)
int crt(int a, int b, int n, int c, int d, int &m) {
    int g = gcd(a, gcd(b, n));
    a /= g, b /= g, n /= g;

    int inv, _;
    if (eea(a, n, inv, _) != 1) {
        return -1;
    }
    b *= inv;

    g = gcd(c, gcd(d, m));
    c /= g, d /= g, m /= g;

    if (eea(c, m, inv, _) != 1) {
        return -1;
    }
    d *= inv;

    g = eea(n, m, inv, _);
    if ((d - b) % g) {
        return -1;
    }
    n /= g;
    m *= n;
    // now, m is new modular

    int ret = (__int128(n) * inv % m * (d - b) + b) % m;
    if (ret < 0) {
        ret += m;
    }
    return ret;
}


signed main() {
    struct stat stt; fstat(0, &stt);
    INPUT = (char *)mmap(0, stt.st_size, PROT_READ, MAP_SHARED, 0, 0);

    int TC; get(TC);
    while (TC--) {
        int A, B, C, a, b, c; get(A); get(B); get(C); get(a); get(b); get(c);
        int x = crt(1, a, A, 1, b, B);
        if (x == -1) {
            put(-1); *OUTPUT++ = '\n';
            continue;
        }
        x = crt(1, c, C, 1, x, B);
        if (x == -1) {
            put(-1); *OUTPUT++ = '\n';
            continue;
        }
        if (x == 0) {
            x = B;
        }
        put(x); *OUTPUT++ = '\n';
    }

    write(1, writebuf, OUTPUT - writebuf);

    return 0;
}