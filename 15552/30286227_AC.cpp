#include<bits/stdc++.h>
#include<sys/stat.h>
#include<sys/mman.h>
#include<unistd.h>
// #define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;


signed main() {
    struct stat stt; fstat(0, &stt);
    const int SZ = 1<<20;
    char writebuf[SZ];
    char *INPUT = (char*)mmap(0, stt.st_size, PROT_READ, MAP_SHARED, 0, 0);
    char *OUTPUT = writebuf;
    auto readint = [&INPUT](int &n) {
        n = 0;

        // bool flag = 0;
        // if (*INPUT == '-') {
            // flag = 1;
            // ++INPUT;
        // }

        for (char i = *INPUT++; i & 16; n = (n<<1) + (n<<3) + (i & 15), i = *INPUT++);

        // if (flag) n = -n;
    };
    auto writeint = [&OUTPUT, &writebuf](int n) {
        int sz = OUTPUT - writebuf;
        if (SZ - sz <= 30) {
            write(1, writebuf, sz);
            OUTPUT = writebuf;
        }

        if (!n) {
            *OUTPUT++ = '0';
            return;
        }

        // if (n < 0) {
            // *OUTPUT++ = '-';
            // n = -n;
        // }

        char *tmp = OUTPUT;
        for (; n; *OUTPUT++ = n%10 | 48, n/=10);
        reverse(tmp, OUTPUT);
    };

    int TC; readint(TC);
    int a,b;
    while (TC--) {
        readint(a); readint(b);
        writeint(a+b); *OUTPUT++ = '\n';
    }

    write(1, writebuf, OUTPUT - writebuf);
    return 0;
}