#include<bits/stdc++.h>
#include<sys/stat.h>
#include<sys/mman.h>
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
const int BUF_SZ = 1 << 20;
char writebuf[BUF_SZ];
char *INPUT, *OUTPUT = writebuf;

inline void readint(int &n) {
    n = 0;

    bool flag = 0;
    if (*INPUT == '-') {
        flag = 1;
        ++INPUT;
    }

    for (char i = *INPUT++; i & 16; n = (n << 1) + (n << 3) + (i & 15), i = *INPUT++);

    if (flag) n = -n;
}

inline void writeint(int n) {
    int sz = OUTPUT - writebuf;
    if (BUF_SZ - sz < 25) {
        write(1, writebuf, sz);
        OUTPUT = writebuf;
    }

    if (!n) {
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


signed main() {
    struct stat stt; fstat(0, &stt);
    INPUT = (char *)mmap(0, stt.st_size, PROT_READ, MAP_SHARED, 0, 0);


    int n, L; readint(n); readint(L);

    vector<int> A(n + 5);
    for (int i = 1; i <= n; i++) readint(A[i]);

    deque<int> dq;

    for (int i = 1; i <= n; i++) {
        while (sz(dq) && A[dq.back()] >= A[i]) dq.pop_back();
        while (sz(dq) && dq.front() <= i - L) dq.pop_front();
        dq.push_back(i);
        writeint(A[dq.front()]); *OUTPUT++ = ' ';
    }

    *OUTPUT++ = '\n';
    write(1, writebuf, OUTPUT - writebuf);

    return 0;
}