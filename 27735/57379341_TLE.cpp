#include <bits/stdc++.h>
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

const int BUCKET_NUM = 30;
const int BUCKET_SIZE = 100'000 / BUCKET_NUM;

vector<ll> level[BUCKET_SIZE + 5];
vector<set<pair<ll, int>>> bucket[BUCKET_SIZE + 5];

ll leftOil[20020];

int _L[20020];
int _R[20020];

void Main(int testCase) {

    int n, Q;
    cin >> n >> Q;

    int balIdx = 0;
    int last = 0;

    int outBucketNum = (n + BUCKET_SIZE - 1) / BUCKET_SIZE;

    for (int i = 0, left = n; i < outBucketNum; i++, left -= BUCKET_SIZE) {
        assert(left > 0);
        int inBucketNum = (left + BUCKET_SIZE - 1) / BUCKET_SIZE;
        level[i].resize(inBucketNum);
        bucket[i].resize(inBucketNum);
    }

    vector<int> res;
    res.reserve(20020);

    vector<int> box;
    box.reserve(20020);

    for (int q = 0; q < Q; q++) {
        int type;
        cin >> type;

        if (type == 1) {
            int L, R, T;
            cin >> L >> R >> T;

            L ^= last;
            R ^= last;

            --L, --R;

            _L[balIdx] = L;
            _R[balIdx] = R;

            int outBucketIdx = L / BUCKET_SIZE;
            int inBucketIdx = (R - L) / BUCKET_SIZE;

            leftOil[balIdx] = T + level[outBucketIdx][inBucketIdx];

            bucket[outBucketIdx][inBucketIdx].emplace(leftOil[balIdx], balIdx);

            ++balIdx;

        } else {
            int I, C;
            cin >> I >> C;

            I ^= last;
            --I;

            int lastBucketIdx = I / BUCKET_SIZE;

            res.clear();

            for (int i = 0, st = 0, left = n; i <= lastBucketIdx;
                 i++, left -= BUCKET_SIZE, st += BUCKET_SIZE) {
                assert(st <= I);

                int inBucketNum = (left + BUCKET_SIZE - 1) / BUCKET_SIZE;

                assert(level[i].size() == inBucketNum);

                int myIdx = (I - st) / BUCKET_SIZE;

                int r = (I - st) % BUCKET_SIZE;

                if (i == lastBucketIdx) {
                    for (int j = myIdx; j < inBucketNum; j++) {
                        auto it = bucket[i][j].begin();
                        auto jt = bucket[i][j].end();

                        box.clear();

                        while (it != jt) {
                            auto idx = it->second;
                            int L = _L[idx];
                            int R = _R[idx];
                            if (L <= I && I <= R) {
                                leftOil[idx] -= C;

                                if (leftOil[idx] <= level[i][j]) {
                                    res.push_back(idx);
                                } else {
                                    box.push_back(idx);
                                }
                                it = bucket[i][j].erase(it);
                            } else {
                                ++it;
                            }
                        }

                        for (auto idx : box) {
                            bucket[i][j].emplace(leftOil[idx], idx);
                        }
                    }
                } else {

                    if (r != 0) {
                        auto it = bucket[i][myIdx].begin();
                        auto jt = bucket[i][myIdx].end();

                        box.clear();

                        while (it != jt) {
                            auto idx = it->second;
                            int L = _L[idx];
                            int R = _R[idx];
                            if (L <= I && I <= R) {
                                leftOil[idx] -= C;

                                if (leftOil[idx] <= level[i][myIdx]) {
                                    res.push_back(idx);
                                } else {
                                    box.push_back(idx);
                                }
                                it = bucket[i][myIdx].erase(it);
                            } else {
                                ++it;
                            }
                        }

                        for (auto idx : box) {
                            bucket[i][myIdx].emplace(leftOil[idx], idx);
                        }
                    }

                    for (int j = myIdx + (r != 0); j < inBucketNum; j++) {
                        level[i][j] += C;
                        auto it = bucket[i][j].begin();
                        auto jt = bucket[i][j].end();

                        while (it != jt && it->first <= level[i][j]) {
                            res.push_back(it->second);
                            it = bucket[i][j].erase(it);
                        }
                    }
                }
            }

            sort(all(res));

            cout << sz(res) << ' ';
            for (auto dap : res) {
                cout << dap + 1 << ' ';
            }
            cout << '\n';

            last = sz(res);
        }
    }
}

signed main() {
#ifdef LOCAL
    freopen("output.txt", "w", stdout);
    freopen("debug.txt", "w", stderr);
#endif
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout << fixed << setprecision(20);

    int TestCase = 1;
    // cin >> TestCase;

    for (int testCase = 0; testCase < TestCase; testCase++) {
        Main(testCase);
    }

    return 0;
}