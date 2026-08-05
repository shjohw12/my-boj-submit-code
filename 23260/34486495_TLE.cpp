#pragma GCC optimize("Ofast,unroll-loops")
#pragma GCC target("sse,sse2,sse3,ssse3,sse4,avx,avx2")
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



const char dgt[] = "00010203040506070809101112131415161718192021222324252627282930313233343536373839404142434445464748495051525354555657585960616263646566676869707172737475767778798081828384858687888990919293949596979899";
const int BUF_SZ = 1 << 5;
char writebuf[BUF_SZ];
char *INPUT, *OUTPUT = writebuf;

inline void get(int &n) {
    n = 0;

    for (char i = *INPUT++; i & 16; n = (n << 1) + (n << 3) + (i & 15), i = *INPUT++);
}

inline void put(int n) {
    if (n == 0) {
        *OUTPUT++ = '0';
        return;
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




const int mod = int(1e9) + 7;
const int MAXN = 1001001;


int fact[MAXN + 5] = { 1,1 };
int inv[MAXN + 5] = { 1,1 };
int fact_inv[MAXN + 5] = { 1,1 };

int mbs[MAXN + 5];

void init() {
    mbs[1] = 1;
    for (int i = 1; i <= MAXN; i++) {
        for (int j = i * 2; j <= MAXN; j += i) {
            mbs[j] -= mbs[i];
        }
    }
    for (int i = 2; i <= MAXN; i++) {
        fact[i] = ll(fact[i - 1]) * i % mod;
    }
    for (int i = 2; i <= MAXN; i++) {
        inv[i] = ll(inv[mod % i]) * (mod - mod / i) % mod;
    }
    for (int i = 2; i <= MAXN; i++) {
        fact_inv[i] = ll(fact_inv[i - 1]) * inv[i] % mod;
    }
}

int comb(int n, int r) {
    return n >= r && r >= 0 ? ll(fact[n]) * fact_inv[n - r] % mod * fact_inv[r] % mod : 0;
}

int perm(int n, int r) {
    return n >= r && r >= 0 ? ll(fact[n]) * fact_inv[n - r] % mod : 0;
}


int cnt[1001001];

signed main() {
    struct stat stt; fstat(0, &stt);
    INPUT = (char *)mmap(0, stt.st_size, PROT_READ, MAP_SHARED, 0, 0);

    init();

    int n, K; get(n); get(K);

    int res = comb(n, K);

    for (int i = 1; i <= n; i++) {
        int a; get(a);
        for (int j = 1; j * j <= a; ++j) {
            if (a % j == 0) {
                ++cnt[j];
                if (j * j != a) {
                    ++cnt[a / j];
                }
            }
        }
    }

    for (int i = 2; i < MAXN; i++) {
        if (mbs[i] == 0) {
            continue;
        }
        if (mbs[i] == 1) {
            res += comb(cnt[i], K);
            if (res >= mod) {
                res -= mod;
            }
        }
        else {
            res -= comb(cnt[i], K);
            if (res < 0) {
                res += mod;
            }
        }
    }

    put(res); *OUTPUT++ = '\n';

    write(1, writebuf, OUTPUT - writebuf);


    return 0;
}