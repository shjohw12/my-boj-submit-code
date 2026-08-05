/* pragma */
#pragma GCC optimize("Ofast,unroll-loops")
#pragma GCC target("sse,sse2,sse3,ssse3,sse4,avx,avx2")
#include <bits/stdc++.h>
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

const int LOG = 27;
const int BAL = 20020;
const int JOO = 100100;

ll leftOil[BAL];
vector<int> myNodes[BAL];
vector<ll> key[BAL];
vector<ll> installAdded[BAL]; // 알람이 설치된 시점의 added

template <typename T> struct heapset {
    priority_queue<T, vector<T>, greater<T>> pq, ers;

    void push(T x) { pq.push(x); }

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

random_device rdd;
mt19937 rng(rdd());
inline int rand(int mn, int mx) {
    return uniform_int_distribution<int>(mn, mx)(rng);
}

void Main(int testCase) {
    //
    int n, Q;
    cin >> n >> Q;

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

    vector<int> res;
    res.reserve(BAL);

    while (Q--) {
        int type;
        cin >> type;

        if (type == 1) {
            int L, R, T;
            cin >> L >> R >> T;

            leftOil[balIdx] = T;

            L ^= last;
            R ^= last;
            --L;
            --R;

            assert(0 <= L && L <= n - 1);
            assert(0 <= R && R <= n - 1);
            assert(L <= R);

            getRangeNodes(L, R, myNodes[balIdx]);

            int K = myNodes[balIdx].size();

            assert(K <= LOG);

            ll d = (T + K - 1) / K;

            for (int i = 0; i < K; i++) {
                auto node = myNodes[balIdx][i];
                ll value = added[node] + d;
                installAdded[balIdx][i] = added[node];
                alarm[node].push(pair(value, balIdx));
                key[balIdx][i] = value;
            }

            ++balIdx;
        } else {
            int I, C;
            cin >> I >> C;

            I ^= last;
            --I;
            assert(0 <= I && I <= n - 1);

            nodes.clear();
            getPointNodes(I, nodes);

            res.clear();

            for (auto node : nodes) {
                added[node] += C;

                while (alarm[node].size() > 0) {
                    auto top = alarm[node].top();

                    if (top.first <= added[node]) {
                        auto idx = top.second;

                        auto &resetNodes = myNodes[idx];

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

                            ll d = (leftOil[idx] + K - 1) / K;

                            for (int i = 0; i < K; i++) {
                                auto resetNode = resetNodes[i];

                                ll value = added[resetNode] + d;

                                // 2 * (K - 1)
                                if (((K - 1) << 1) < d) {
                                    if (i == K - 1) {
                                        value -= ((K - 1) << 1);
                                    } else {
                                        value += 2;
                                    }
                                }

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

            cout << sz(res) << ' ';
            sort(all(res));
            for (auto x : res) {
                cout << x + 1 << ' ';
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