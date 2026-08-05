#include <bits/stdc++.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(), (x).end()
using namespace std;
using ll = long long;
constexpr int INF = 0x3f3f3f3f3f3f3f3f;
constexpr int MINF = 0xc0c0c0c0c0c0c0c0;

#ifdef LOCAL
template <typename T, typename U>
ostream &operator<<(ostream &os, pair<T, U> p) {
    return os << '(' << p.first << ' ' << p.second << ')';
}
template <typename T, size_t N> struct tuplePrinter {
    static ostream &print(ostream &os, T t) {
        return tuplePrinter<T, N - 1>::print(os, t) << ' ' << get<N - 1>(t);
    }
};
template <typename T> struct tuplePrinter<T, 1> {
    static ostream &print(ostream &os, T t) { return os << get<0>(t); }
};
template <typename... args>
ostream &print_tuple(ostream &os, tuple<args...> t) {
    return tuplePrinter<decltype(t), sizeof...(args)>::print(os << '(', t)
           << ')';
}
template <typename... args>
ostream &operator<<(ostream &os, const tuple<args...> t) {
    return print_tuple(os, t);
}
template <typename T, typename U, typename V>
ostream &operator<<(ostream &os, priority_queue<T, U, V> v) {
    bool flag = false;
    os << '[';
    while (sz(v)) {
        if (flag) {
            os << ' ';
        }
        flag = true;
        os << v.top();
        v.pop();
    }
    os << ']';
    return os;
}
template <typename C,
          typename T = typename enable_if<!is_same<C, string>::value,
                                          typename C::value_type>::type>
ostream &operator<<(ostream &os, C container) {
    bool flag = false;
    os << '[';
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
template <typename Head, typename... Tail> void debug_out(Head H, Tail... T) {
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

const char dgt[] =
    "00010203040506070809101112131415161718192021222324252627282930313233343536"
    "37383940414243444546474849505152535455565758596061626364656667686970717273"
    "7475767778798081828384858687888990919293949596979899";
const int BUF_SZ = 1 << 20;
char readbuf[BUF_SZ], writebuf[BUF_SZ];
char *INPUT = readbuf, *OUTPUT = writebuf;

// mmap
inline void get(signed &n) {
    n = 0;
    bool flag = false;
    if (*INPUT == '-') {
        flag = true;
        ++INPUT;
    }
    for (char i = *INPUT++; i & 16;
         n = (n << 1) + (n << 3) + (i & 15), i = *INPUT++)
        ;
    if (flag) {
        n = -n;
    }
}

inline void get(ll &n) {
    n = 0;
    bool flag = false;
    if (*INPUT == '-') {
        flag = true;
        ++INPUT;
    }
    for (char i = *INPUT++; i & 16;
         n = (n << 1) + (n << 3) + (i & 15), i = *INPUT++)
        ;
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
    } else if (n > 0) {
        *OUTPUT++ = n | 48;
    }
    reverse(tmp, OUTPUT);
}

int level[1010]; // i번째 bucket은 level[i] 만큼 더해져있음
// using node = pair<int, int>;

set<pair<int, signed>> bucket[1010]; // 가동되기까지 남은 기름

set<pair<signed, signed>> juIdx[1010];

int my[200200];

int ju[200200];

void Main(int testCase) {
    //

    int n, Q;
    get(n);
    get(Q);

    int last = 0;
    int currentIdx = 0;

    int lastBucketIdx = (n - 1) / 100;

    for (int i = 0; i < Q; i++) {
        int t;
        get(t);

        if (t == 1) {
            int L, T;

            // cin >> L >> T;
            get(L);
            get(T);

            L ^= last;
            --L;

            int bucketIdx = L / 100;

            my[currentIdx] = T + level[bucketIdx];
            ju[currentIdx] = L;
            bucket[bucketIdx].emplace(my[currentIdx], currentIdx);
            juIdx[bucketIdx].emplace(L, currentIdx);
            ++currentIdx;
        } else {
            int I, C;
            // cin >> I >> C;
            get(I);
            get(C);

            I ^= last;
            --I;

            int bucketIdx = I / 100;

            bool flag = true;

            if (I % 100 != 0) {
                flag = false;
                auto it = juIdx[bucketIdx].lower_bound(pair(I, 0));

                while (it != juIdx[bucketIdx].end()) {
                    int idx = it->second;

                    auto iit = bucket[bucketIdx].find(pair(my[idx], idx));

                    assert(iit != bucket[bucketIdx].end());

                    bucket[bucketIdx].erase(iit);

                    my[idx] -= C;
                    bucket[bucketIdx].emplace(my[idx], idx);

                    ++it;
                }
            }

            vector<int> res;

            while (bucketIdx <= lastBucketIdx) {
                level[bucketIdx] += flag ? C : 0;
                flag = true;
                auto it = bucket[bucketIdx].begin();
                while (it != bucket[bucketIdx].end() &&
                       it->first <= level[bucketIdx]) {

                    int idx = it->second;

                    res.push_back(idx);
                    it = bucket[bucketIdx].erase(it);

                    juIdx[bucketIdx].erase(pair(ju[idx], idx));
                }
                ++bucketIdx;
            }

            put(sz(res));
            *OUTPUT++ = ' ';
            // cout << sz(res) << ' ';
            sort(all(res));
            for (auto x : res) {
                put(x + 1);
                *OUTPUT++ = ' ';
                // cout << x + 1 << ' ';
            }
            *OUTPUT++ = '\n';

            // cout << '\n';
            last = sz(res);
        }
    }
}

signed main() {
#ifdef LOCAL
    freopen("output.txt", "w", stdout);
    freopen("debug.txt", "w", stderr);
#endif
    // ios::sync_with_stdio(0);
    // cin.tie(0);
    // cout << fixed << setprecision(20);
    struct stat stt;
    fstat(0, &stt);
    INPUT = (char *)mmap(0, stt.st_size, PROT_READ, MAP_SHARED, 0, 0);
    // read(0, readbuf, BUF_SZ);
    // fread(readbuf, sizeof(char), BUF_SZ, stdin);

    int TestCase = 1;
    // cin >> TestCase;

    for (int testCase = 0; testCase < TestCase; testCase++) {
        Main(testCase);
    }

    write(1, writebuf, OUTPUT - writebuf);

    return 0;
}