// #pragma GCC optimize("Ofast")
// #pragma GCC target("sse,sse2,sse3,ssse3,sse4,avx,avx2")
#include<bits/stdc++.h>
#include<sys/stat.h>
#include<sys/mman.h>
#include<unistd.h>
// #include<ext/pb_ds/assoc_container.hpp>
// #include<ext/pb_ds/tree_policy.hpp>
// #include<ext/rope>
// #define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

#ifdef LOCAL
ostream &operator<<(ostream &os, pair<auto, auto> p) {
    return os << '(' << p.first << ' ' << p.second << ')';
}
ostream &operator<<(ostream &os, tuple<auto, auto, auto> t) {
    return os << '(' << get<0>(t) << ' ' << get<1>(t) << ' ' << get<2>(t) << ')';
}
ostream &operator<<(ostream &os, tuple<auto, auto, auto, auto> t) {
    return os << '(' << get<0>(t) << ' ' << get<1>(t) << ' ' << get<2>(t) << ' ' << get<3>(t) << ')';
}
ostream &operator<<(ostream &os, tuple<auto, auto, auto, auto, auto> t) {
    return os << '(' << get<0>(t) << ' ' << get<1>(t) << ' ' << get<2>(t) << ' ' << get<3>(t) << ' ' << get<4>(t) << ')';
}
template<typename C, typename T = typename enable_if<!is_same<C, string>::value, typename C::value_type>::type>
ostream &operator<<(ostream &os, C container) {
    os << '[';
    bool flag = false;
    for (auto x : container) {
        if (flag) {
            os << ' ';
        }
        flag = true;
        os << x;
    }
    return os << ']';
}
void debug_out() { cerr << endl; }
template<typename Head, typename... Tail>
void debug_out(Head H, Tail... T) {
    cerr << H;
    if (sizeof...(T)) {
        cerr << ", ";
    }
    debug_out(T...);
}
#define debug(...) cerr << #__VA_ARGS__ << " = ", debug_out(__VA_ARGS__)
#else
#define debug(...) 0xF
#endif

const char dgt[] = "00010203040506070809101112131415161718192021222324252627282930313233343536373839404142434445464748495051525354555657585960616263646566676869707172737475767778798081828384858687888990919293949596979899";
const int BUF_SZ = 1 << 20;
char readbuf[BUF_SZ], writebuf[BUF_SZ];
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

inline void get(long long &n) {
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

    for (int i = (n % 100) << 1; n > 99; n /= 100, i = (n % 100) << 1) {
        *OUTPUT++ = dgt[i | 1];
        *OUTPUT++ = dgt[i];
    }

    if (n > 9) {
        n <<= 1;
        *OUTPUT++ = dgt[n | 1];
        *OUTPUT++ = dgt[n];
    }
    else if (n > 0) {
        *OUTPUT++ = n | 48;
    }

    reverse(tmp, OUTPUT);
}

inline void put(long long n) {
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

    for (int i = (n % 100) << 1; n > 99; n /= 100, i = (n % 100) << 1) {
        *OUTPUT++ = dgt[i | 1];
        *OUTPUT++ = dgt[i];
    }

    if (n > 9) {
        n <<= 1;
        *OUTPUT++ = dgt[n | 1];
        *OUTPUT++ = dgt[n];
    }
    else if (n > 0) {
        *OUTPUT++ = n | 48;
    }

    reverse(tmp, OUTPUT);
}




const int MAXN = 500500;


struct SEG {
    using T = pi;

    int node_size, bias;
    // vector<T> A;
    array<T, MAXN * 2> A;

    // void init(int st, int en) {
    //     if (st > en) {
    //         return;
    //     }
    //     node_size = en - st + 1;
    //     bias = -st;

    //     // A.resize(node_size * 2 + 5);

    //     fill(A.begin(), A.begin() + node_size * 2 + 5, T());
    //     // fill(A.begin(), A.begin() + node_size * 2 + 5, inf);
    //     // fill(A.begin(), A.begin() + node_size * 2 + 5, minf);
    // }

    void init(int st, int en, auto origin) {
        if (st > en) {
            return;
        }
        node_size = en - st + 1;
        bias = -st;

        for (int i = node_size, j = st; j <= en; i++, j++) {
            A[i] = pi(origin[j], j);
        }
        for (int i = node_size - 1; i; i--) {
            // A[i] = A[i << 1] + A[i << 1 | 1];
            A[i] = min(A[i << 1], A[i << 1 | 1]);
            // A[i] = max(A[i << 1], A[i << 1 | 1]);
        }
    }

    T solve(int le, int ri) {
        // T ret = T();
        T ret = pi(inf, inf);
        // T ret = minf;

        for (le += node_size + bias, ri += node_size + bias; le <= ri; le >>= 1, ri >>= 1) {
            if (le & 1) {
                // ret += A[le];
                ret = min(ret, A[le]);
                // ret = max(ret, A[le]);
                ++le;
            }
            if (~ri & 1) {
                // ret += A[ri];
                ret = min(ret, A[ri]);
                // ret = max(ret, A[ri]);
                --ri;
            }
        }
        return ret;
    }

    void update(int idx, T val) {
        idx += node_size + bias;

        A[idx] = val;
        // A[idx] += val;

        for (idx >>= 1; idx; idx >>= 1) {
            // A[idx] = A[idx << 1] + A[idx << 1 | 1];
            A[idx] = min(A[idx << 1], A[idx << 1 | 1]);
            // A[idx] = max(A[idx << 1], A[idx << 1 | 1]);
        }
    }
} seg;





struct BIT {
    int node_size, bias;
    int all;
    // vector<int> A;
    array<int, MAXN> A;

    // void init(int st, int en) {
    //     if (st > en) {
    //         return;
    //     }
    //     node_size = en - st + 1;
    //     bias = 1 - st;

    //     // A.resize(node_size + 5);

    //     fill(all(A), 0);
    // }

    void init(int st, int en) {
        if (st > en) {
            return;
        }
        node_size = en - st + 1;
        all = en - st + 1;
        bias = 1 - st;

        fill(all(A), 1);

        // for (int i = 1, j = st; j <= en; i++, j++) {
            // A[i] = origin[j];
        // }

        for (int i = 1; i <= node_size; i++) {
            int j = i + (i & -i);
            if (j <= node_size) {
                A[j] += A[i];
            }
        }
    }

    int solve(int idx) {
        idx += bias;
        int ret = 0;
        for (; idx; idx -= idx & -idx) {
            ret += A[idx];
        }
        return ret;
    }

    void update(int idx, int val) {
        idx += bias;
        for (; idx <= node_size; idx += idx & -idx) {
            A[idx] += val;
        }
    }

    int find_kth(int k) {
        int sum = 0, pos = 0;
        for (int i = __lg(node_size); i >= 0; i--) {
            int pos_nxt = pos | (1 << i);
            if (pos_nxt < node_size && sum + A[pos_nxt] < k) {
                pos = pos_nxt;
                sum += A[pos];
            }
        }
        return pos + 1 - bias;
    }
} bit;





signed main() {
#ifdef LOCAL
    freopen("debug.txt", "w", stderr);
    freopen("output.txt", "w", stdout);
#endif
    // ios::sync_with_stdio(0);
    // cin.tie(0);
    // cout << fixed << setprecision(20);
    struct stat stt; fstat(0, &stt);
    INPUT = (char *)mmap(0, stt.st_size, PROT_READ, MAP_SHARED, 0, 0);
    // read(0, readbuf, BUF_SZ);
    // fread(readbuf, sizeof(char), BUF_SZ, stdin);




    int n; get(n);
    long long K; get(K);

    vector<int> a(n);

    for (int i = 0; i < n; i++) {
        get(a[i]);
    }

    seg.init(0, n - 1, a.begin());
    bit.init(0, n - 1);

    vector<int> res;

    for (int i = 0; i < n; i++) {
        int r = K + 1 > bit.all ? n - 1 : bit.find_kth(K + 1);

        auto [val, idx] = seg.solve(0, r);

        K -= bit.solve(idx) - 1;

        res.push_back(val);

        seg.update(idx, pi(inf, inf));
        bit.update(idx, -1);
    }

    if (K % 2 == 1) {
        bool eq = false;
        for (int i = 1; i < n; i++) {
            if (res[i] == res[i - 1]) {
                eq = true;
                break;
            }
        }

        if (eq == false) {
            swap(res[n - 1], res[n - 2]);
        }
    }

    for (auto x : res) {
        put(x); *OUTPUT++ = ' ';
    }

    *OUTPUT++ = '\n';






    write(1, writebuf, OUTPUT - writebuf);
    // fwrite(writebuf, sizeof(char), OUTPUT - writebuf, stdout);

    return 0;
}