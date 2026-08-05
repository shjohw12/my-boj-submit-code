#pragma GCC optimize("Ofast,unroll-loops")
#pragma GCC target("sse,sse2,sse3,ssse3,sse4,popcnt,abm,mmx,avx,avx2,fma,tune=native")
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


const char dgt[] = "00010203040506070809101112131415161718192021222324252627282930313233343536373839404142434445464748495051525354555657585960616263646566676869707172737475767778798081828384858687888990919293949596979899";
const int BUF_SZ = 1<<20;
char writebuf[BUF_SZ];
char *INPUT, *OUTPUT = writebuf;

inline void readint(int &n) {
    n = 0;

    bool flag = 0;
    if (*INPUT == '-') {
        flag = 1;
        ++INPUT;
    }

    for (char i = *INPUT++; i & 16; n = (n<<1) + (n<<3) + (i & 15), i = *INPUT++);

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
        i = (n%100) << 1;
        *OUTPUT++ = dgt[i|1];
        *OUTPUT++ = dgt[i];
    }

    if (n > 9) {
        n <<= 1;
        *OUTPUT++ = dgt[n|1];
        *OUTPUT++ = dgt[n];
    }
    else if (n) {
        *OUTPUT++ = n | 48;
    }

    reverse(tmp, OUTPUT);
}

using bs = bitset<300>;
int n;
int cnt;
int w;

void dfs(int cur, vector<bs> &adj, vector<vector<int>> &wei, bs &flip, bs &vis, int par = -1) {
    vis.set(cur);
    ++cnt;

    bs aadj = (flip[cur] ? (~adj[cur]) : adj[cur]) ^ flip;

    int nxt = aadj._Find_first();

    while (nxt < n) {
        if (nxt == par) {
            nxt = aadj._Find_next(nxt);
            continue;
        }
        // cycle
        if (vis[nxt]) {
            cnt = -1;
            return;
        }
        w += wei[cur][nxt];
        dfs(nxt, adj, wei, flip, vis, cur);
        if (cnt == -1) return;
        nxt = aadj._Find_next(nxt);
    }
}

signed main() {
    // ios::sync_with_stdio(0); cin.tie(0);
    struct stat stt; fstat(0, &stt);
    INPUT = (char*)mmap(0, stt.st_size, PROT_READ, MAP_SHARED, 0, 0);

    while (1) {
        readint(n);
        if (n == 0) break;

        vector<bs> adj(n);
        vector<vector<int>> wei(n, vector<int>(n));

        for (int i=0; i<n; i++) {
            for (int j=i+1; j<n; j++) {
                int a; readint(a);
                wei[i][j] = wei[j][i] = abs(a);
                if (a > 0) {
                    adj[i].set(j);
                    adj[j].set(i);
                }
            }
        }

        int res = inf;

        for (int i=0; i<n; i++) {
            for (int j=0; j<n; j++) {
                if (i == j) continue;
                if (adj[i][j]) {
                    // 둘다 안바꿈
                    bs flip;
                    for (int k=0; k<n; k++) {
                        if (k == i || k == j) continue;
                        if (adj[i][k]) flip.set(k);
                    }
                    cnt = w = 0;
                    bs vis;
                    dfs(0, adj, wei, flip, vis);
                    if (cnt == n) {
                        res = min(res, w);
                    }

                    flip.reset();
                    flip.set(i); flip.set(j);
                    // 둘다 바꿈
                    for (int k=0; k<n; k++) {
                        if (k == i || k == j) continue;
                        if (!adj[i][k]) flip.set(k);
                    }
                    cnt = w = 0;
                    vis.reset();
                    dfs(0, adj, wei, flip, vis);
                    if (cnt == n) {
                        res = min(res, w);
                    }
                }
                else {
                    // j만 바꿈
                    bs flip;
                    flip.set(j);
                    for (int k=0; k<n; k++) {
                        if (k == i || k == j) continue;
                        if (adj[i][k]) flip.set(k);
                    }
                    cnt = w = 0;
                    bs vis;
                    dfs(0, adj, wei, flip, vis);
                    if (cnt == n) {
                        res = min(res, w);
                    }

                    // i만 바꿈
                    flip.reset();
                    flip.set(i);
                    for (int k=0; k<n; k++) {
                        if (k == i || k == j) continue;
                        if (!adj[i][k]) flip.set(k);
                    }
                    cnt = w = 0;
                    vis.reset();
                    dfs(0, adj, wei, flip, vis);
                    if (cnt == n) {
                        res = min(res, w);
                    }
                }

            }
        }

        if (res == inf) res = -1;
        writeint(res); *OUTPUT++ = '\n';
    }


    write(1, writebuf, OUTPUT - writebuf);
    return 0;
}