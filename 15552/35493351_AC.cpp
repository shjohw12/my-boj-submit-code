#include<bits/stdc++.h>
// mmap
#include<sys/stat.h>
#include<sys/mman.h>
// read, write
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
char readbuf[BUF_SZ];
char writebuf[BUF_SZ];
char *INPUT = readbuf, *OUTPUT = writebuf;


// mmap
inline void get(int &n) {
    n = 0;
    bool flag = false;

    if (*INPUT == '-') {
        flag = true;
        ++INPUT;
    }

    for (char i = *INPUT++; i & 16; n = (n << 1) + (n << 3) + (i & 15), i = *INPUT++);

    if (flag) {
        n = -n;
    }
}


// read
// inline void get(int &n) {
//     n = 0;
//     bool flag = false;

//     if (INPUT == readbuf + BUF_SZ) {
//         read(0, INPUT = readbuf, BUF_SZ);
//     }

//     if (*INPUT == '-') {
//         flag = true;
//         ++INPUT;
//     }

//     if (INPUT == readbuf + BUF_SZ) {
//         read(0, INPUT = readbuf, BUF_SZ);
//     }

//     for (char i = *INPUT++; i & 16; n = (n << 1) + (n << 3) + (i & 15), i = *INPUT++) {
//         if (INPUT == readbuf + BUF_SZ) {
//             read(0, INPUT = readbuf, BUF_SZ);
//         }
//     }

//     if (flag) {
//         n = -n;
//     }
// }


// fread
// inline void get(int &n) {
//     n = 0;
//     bool flag = false;

//     if (INPUT == readbuf + BUF_SZ) {
//         fread(readbuf, sizeof(char), BUF_SZ, stdin);
//     }

//     if (*INPUT == '-') {
//         flag = true;
//         ++INPUT;
//     }

//     if (INPUT == readbuf + BUF_SZ) {
//         fread(readbuf, sizeof(char), BUF_SZ, stdin);
//     }

//     for (char i = *INPUT++; i & 16; n = (n << 1) + (n << 3) + (i & 15), i = *INPUT++) {
//         if (INPUT == readbuf + BUF_SZ) {
//             fread(readbuf, sizeof(char), BUF_SZ, stdin);
//         }
//     }

//     if (flag) {
//         n = -n;
//     }
// }


// write
inline void put(int n) {
    int SZ = OUTPUT - writebuf;
    if (BUF_SZ - SZ < 25) {
        write(1, writebuf, SZ);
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


// fwrite
// inline void put(int n) {
//     int SZ = OUTPUT - writebuf;
//     if (BUF_SZ - SZ < 25) {
//         fwrite(writebuf, sizeof(char), SZ, stdout);
//         OUTPUT = writebuf;
//     }

//     if (n == 0) {
//         *OUTPUT++ = '0';
//         return;
//     }

//     if (n < 0) {
//         *OUTPUT++ = '-';
//         n = -n;
//     }

//     char *tmp = OUTPUT;

//     for (int i; n > 99; n /= 100) {
//         i = (n % 100) << 1;
//         *OUTPUT++ = dgt[i | 1];
//         *OUTPUT++ = dgt[i];
//     }

//     if (n > 9) {
//         n <<= 1;
//         *OUTPUT++ = dgt[n | 1];
//         *OUTPUT++ = dgt[n];
//     }
//     else if (n) {
//         *OUTPUT++ = n | 48;
//     }

//     reverse(tmp, OUTPUT);
// }







signed main() {
    struct stat stt; fstat(0, &stt);
    INPUT = (char *)mmap(0, stt.st_size, PROT_READ, MAP_SHARED, 0, 0);
    // read(0, readbuf, BUF_SZ);
    // fread(readbuf, sizeof(char), BUF_SZ, stdin);


    int TC; get(TC);
    int a, b;
    while (TC--) {
        get(a); get(b);
        put(a + b); *OUTPUT++ = '\n';
    }


    write(1, writebuf, OUTPUT - writebuf);
    // fwrite(writebuf, sizeof(char), OUTPUT - writebuf, stdout);


    return 0;
}