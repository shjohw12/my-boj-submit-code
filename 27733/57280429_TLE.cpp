#include <bits/stdc++.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>
// #define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(), (x).end()
using namespace std;
using ll = long long;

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
const int BUF_SZ = 1 << 18;
char writebuf[BUF_SZ];
char *INPUT, *OUTPUT = writebuf;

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

const int BUCKET_SIZE = 100;
const int BUCKET_NUM = 100'000 / BUCKET_SIZE;

ll level[BUCKET_NUM];

template <typename T> struct heapset {
    priority_queue<T, vector<T>, greater<T>> pq, ers;

    void push(T x) { pq.push(x); }

    // void emplace(T x) { pq.emplace(x); }

    void erase(T x) { ers.push(x); }

    int size() { return sz(pq) - sz(ers); }

    T top() {
        while (sz(pq) && sz(ers) && pq.top() == ers.top()) {
            pq.pop();
            ers.pop();
        }
        return pq.top();
    }
};

heapset<pair<ll, int>> bucket[BUCKET_NUM];
set<pair<int, int>> bucketOilIdx[BUCKET_NUM];

ll leftOil[200200];
int oilIdx[200200];

void Main(int testCase) {
    int n, Q;
    get(n);
    get(Q);

    int last = 0;
    int currentIdx = 0;

    int lastBucketIdx = (n - 1) / BUCKET_SIZE;

    vector<int> res;
    res.reserve(200200);

    for (int i = 0; i < Q; i++) {
        int t;
        get(t);

        if (t == 1) {
            int L, T;
            get(L);
            get(T);

            L ^= last;
            --L;

            int bucketIdx = L / BUCKET_SIZE;

            leftOil[currentIdx] = T + level[bucketIdx];
            oilIdx[currentIdx] = L;

            bucket[bucketIdx].push(pair(leftOil[currentIdx], currentIdx));
            bucketOilIdx[bucketIdx].emplace(L, currentIdx);

            ++currentIdx;
        } else {
            int I, C;
            // cin >> I >> C;
            get(I);
            get(C);

            I ^= last;
            --I;

            int bucketIdx = I / BUCKET_SIZE;

            bool flag = true;

            if (I % BUCKET_SIZE != 0) {
                flag = false;
                auto it = bucketOilIdx[bucketIdx].lower_bound(pair(I, 0));

                while (it != bucketOilIdx[bucketIdx].end()) {
                    int idx = it->second;

                    bucket[bucketIdx].erase(pair(leftOil[idx], idx));
                    leftOil[idx] -= C;
                    bucket[bucketIdx].push(pair(leftOil[idx], idx));

                    ++it;
                }
            }

            res.clear();

            while (bucketIdx <= lastBucketIdx) {
                level[bucketIdx] += flag ? C : 0;
                flag = true;

                while (bucket[bucketIdx].size() > 0) {
                    auto top = bucket[bucketIdx].top();

                    if (top.first <= level[bucketIdx]) {
                        int idx = top.second;

                        res.push_back(idx);
                        bucket[bucketIdx].pq.pop();

                        bucketOilIdx[bucketIdx].erase(pair(oilIdx[idx], idx));
                    } else {
                        break;
                    }
                }

                ++bucketIdx;
            }

            put(sz(res));
            *OUTPUT++ = ' ';
            sort(all(res));
            for (auto x : res) {
                put(x + 1);
                *OUTPUT++ = ' ';
            }
            *OUTPUT++ = '\n';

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