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




using t3 = tuple<int, int, int>;
using t5 = tuple<int, int, int, int, int>;


const int MAXN = 400400;


struct SEG {
    using T = int;

    int node_size, bias;
    // vector<T> A;
    array<T, MAXN * 2> A;

    void init(int st, int en) {
        if (st > en) {
            return;
        }
        node_size = en - st + 1;
        bias = -st;

        // A.resize(node_size * 2 + 5);

        // fill(A.begin(), A.begin() + node_size * 2 + 5, T());
        fill(A.begin(), A.begin() + node_size * 2 + 5, inf);
        // fill(A.begin(), A.begin() + node_size * 2 + 5, minf);
    }

    void init(int st, int en, auto origin) {
        if (st > en) {
            return;
        }
        node_size = en - st + 1;
        bias = -st;

        for (int i = node_size, j = st; j <= en; i++, j++) {
            A[i] = origin[j];
        }
        for (int i = node_size - 1; i; i--) {
            // A[i] = A[i << 1] + A[i << 1 | 1];
            A[i] = min(A[i << 1], A[i << 1 | 1]);
            // A[i] = max(A[i << 1], A[i << 1 | 1]);
        }
    }

    T solve(int le, int ri) {
        // T ret = T();
        T ret = inf;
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



priority_queue<int, vector<int>, greater<int>> heap[MAXN];

int inv[MAXN];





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




    int n, Q;
    get(n);
    get(Q);

    vector<int> zip(n + Q);
    vector<t5> A(n + Q);

    for (int i = 0; i < n; i++) {
        auto &[y, l, r, w, idx] = A[i];
        get(l);
        get(r);
        get(y);
        get(w);
        zip[i] = w;
        idx = i;
    }

    for (int i = 0; i < Q; i++) {
        int x, y;
        get(x);
        get(y);
        zip[n + i] = x;
        A[n + i] = t5(y, minf, x, i, 0);
    }


    vector<vector<int>> res(Q);

    sort(all(A));

    sort(all(zip));
    zip.erase(unique(all(zip)), zip.end());

    seg.init(0, sz(zip) - 1);

    vector<t3> v;

    for (auto [y, a, b, c, d] : A) {
        while (sz(v)) {
            auto [yy, idx, r] = v.back();
            if (yy != y) {
                heap[idx].push(r);
                if (heap[idx].top() == r) {
                    seg.update(idx, r);
                    inv[r] = idx;
                }
                v.pop_back();
            }
            else {
                break;
            }
        }

        // 레이저
        if (a == minf) {
            b = lower_bound(all(zip), b) - zip.begin();

            heap[b].push(c);

            if (heap[b].top() == c) {
                seg.update(b, c);
                inv[c] = b;
            }
        }
        // 벽
        else {
            a = lower_bound(all(zip), a) - zip.begin();
            b = upper_bound(all(zip), b) - zip.begin() - 1;

            c = lower_bound(all(zip), c) - zip.begin();

            int ret = seg.solve(a, b);

            if (ret != inf) {
                // 이 벽은 ret 번 레이저에 의해 파괴됨
                res[ret].push_back(d);

                int idx = inv[ret];

                heap[idx].pop();

                if (sz(heap[idx]) == 0) {
                    seg.update(idx, inf);
                }
                else {
                    seg.update(idx, heap[idx].top());
                    inv[heap[idx].top()] = idx;
                }

                v.emplace_back(y, c, ret);
            }
        }
    }


    for (int i = 0; i < Q; i++) {
        if (sz(res[i]) == 0) {
            put(0);
            *OUTPUT++ = '\n';
        }
        else {
            put(sz(res[i]));
            *OUTPUT++ = '\n';
            for (auto x : res[i]) {
                put(x + 1);
                *OUTPUT++ = ' ';
            }
            *OUTPUT++ = '\n';
        }
    }








    write(1, writebuf, OUTPUT - writebuf);
    // fwrite(writebuf, sizeof(char), OUTPUT - writebuf, stdout);

    return 0;
}