#include <bits/stdc++.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>
// #define int ll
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

const int LOG = 30;
const int BAL = 20000;
const int JOO = 100000;

int leftOil[BAL];
vector<int> myNodes[BAL];
vector<ll> key[BAL];
vector<ll> installAdded[BAL]; // 알람이 설치된 시점의 added

#define alarm _alarm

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

heapset<pair<ll, int>> alarm[2 * JOO];
ll added[2 * JOO];

void Main(int testCase) {
    //
    int n, Q;
    get(n);
    get(Q);

    for (int i = 0; i < BAL; i++) {
        myNodes[i].reserve(LOG);
        key[i].resize(LOG);
        installAdded[i].resize(LOG);
    }

    auto getRangeNodes = [n](int l, int r, vector<int> &ret) {
        l += n, r += n;
        while (l <= r) {
            if (l & 1) {
                ret.push_back(l);
                ++l;
            }

            if (~r & 1) {
                ret.push_back(r);
                --r;
            }

            l >>= 1;
            r >>= 1;
        }
    };

    auto getPointNodes = [n](int x, vector<int> &ret) {
        x += n;

        while (x > 0) {
            ret.push_back(x);
            x >>= 1;
        }
    };

    int balIdx = 0;
    int last = 0;

    vector<int> nodes;
    nodes.reserve(LOG);

    // getRangeNodes(0, n - 1, nodes);
    // debug(nodes);

    vector<int> res;
    res.reserve(BAL);

    while (Q--) {
        int type;
        get(type);

        if (type == 1) {
            int L, R, T;
            get(L);
            get(R);
            get(T);

            leftOil[balIdx] = T;

            L ^= last;
            R ^= last;
            --L;
            --R;

            getRangeNodes(L, R, myNodes[balIdx]);

            // debug(balIdx, myNodes[balIdx]);

            int K = myNodes[balIdx].size();

            assert(K <= LOG);

            for (int i = 0; i < K; i++) {
                auto node = myNodes[balIdx][i];
                ll value = added[node] + (T + K - 1) / K;
                installAdded[balIdx][i] = added[node];
                alarm[node].push(pair(value, balIdx));
                key[balIdx][i] = value;
            }

            ++balIdx;
        } else {
            int I, C;
            get(I);
            get(C);

            I ^= last;
            --I;

            nodes.clear();
            getPointNodes(I, nodes);

            // debug(nodes);

            res.clear();

            for (auto node : nodes) {
                added[node] += C;

                while (alarm[node].size() > 0) {
                    auto top = alarm[node].top();

                    // debug(alarm[node]);

                    if (top.first <= added[node]) {

                        // debug("hi");
                        auto idx = top.first;

                        auto &resetNodes = myNodes[idx];
                        // debug(resetNodes);

                        ll add = 0;

                        for (int i = 0; i < resetNodes.size(); i++) {
                            auto resetNode = resetNodes[i];

                            add += added[resetNode] - installAdded[idx][i];

                            alarm[resetNode].erase(pair(key[idx][i], idx));
                        }

                        leftOil[idx] -= add;

                        if (leftOil[idx] <= 0) {
                            res.push_back(idx);
                        } else {
                            // 재설치
                            int K = resetNodes.size();
                            for (int i = 0; i < K; i++) {
                                auto resetNode = resetNodes[i];

                                ll value = added[resetNode] +
                                           (leftOil[idx] + K - 1) / K;

                                installAdded[idx][i] = added[resetNode];

                                alarm[resetNode].push(pair(value, idx));
                                key[idx][i] = value;
                            }
                        }

                    } else {
                        break;
                    }
                }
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

    int TestCase = 1;
    // cin >> TestCase;

    for (int testCase = 0; testCase < TestCase; testCase++) {
        Main(testCase);
    }

    write(1, writebuf, OUTPUT - writebuf);

    return 0;
}