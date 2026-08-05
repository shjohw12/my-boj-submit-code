#include<bits/stdc++.h>
// read
#include<sys/stat.h>
#include<sys/mman.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

char *INPUT;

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

inline string i2s(int i) {
    string ret;
    while (i) {
        ret.push_back('0' + (i % 10));
        i /= 10;
    }
    reverse(all(ret));
    return ret;
}

inline int s2i(string s) {
    reverse(all(s));
    int ret = 0;
    while (sz(s)) {
        ret = ret * 10 + (s.back() - '0');
        s.pop_back();
    }
    return ret;
}






signed main() {
    // ios::sync_with_stdio(0); cin.tie(0);
    struct stat stt; fstat(0, &stt);
    INPUT = (char *)mmap(0, stt.st_size, PROT_READ, MAP_SHARED, 0, 0);


    int TC; readint(TC);
    for (int tc = 1; tc <= TC; tc++) {
        int a, b; readint(a); readint(b);
        printf("%lld\n", a + b);

    }


    return 0;
}