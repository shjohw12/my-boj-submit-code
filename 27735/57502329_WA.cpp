#include <bits/stdc++.h>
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

int leftOil[20020];
vector<int> myNodes[20020];
vector<ll> key[20020];

set<pair<ll, int>> alarm[2 * 100100];
ll installAdded[2 * 100100]; // 알람이 설치된 시점의 added
ll added[2 * 100100];

void Main(int testCase) {
    //
    int n, Q;
    cin >> n >> Q;

    for (int i = 0; i < 20020; i++) {
        myNodes[i].reserve(30);
        key[i].resize(30);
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
    nodes.reserve(30);

    // getRangeNodes(0, n - 1, nodes);
    // debug(nodes);

    vector<int> res;
    res.reserve(20020);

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

            getRangeNodes(L, R, myNodes[balIdx]);

            debug(balIdx, myNodes[balIdx]);

            int K = myNodes[balIdx].size();

            assert(K <= 30);

            for (int i = 0; i < K; i++) {
                auto node = myNodes[balIdx][i];
                ll value = added[node] + (T + K - 1) / K;
                installAdded[node] = added[node];
                alarm[node].emplace(value, balIdx);
                key[balIdx][i] = value;
            }

            ++balIdx;
        } else {
            int I, C;
            cin >> I >> C;

            I ^= last;
            --I;

            nodes.clear();
            getPointNodes(I, nodes);

            // debug(nodes);

            res.clear();

            for (auto node : nodes) {
                added[node] += C;

                while (alarm[node].begin() != alarm[node].end()) {
                    auto it = alarm[node].begin();

                    // debug(alarm[node]);

                    if (it->first <= added[node]) {

                        // debug("hi");
                        auto idx = it->second;

                        auto &resetNodes = myNodes[idx];
                        // debug(resetNodes);

                        ll add = 0;

                        for (int i = 0; i < resetNodes.size(); i++) {
                            auto resetNode = resetNodes[i];

                            add += added[resetNode] - installAdded[resetNode];

                            if (resetNode != node) {
                                assert(alarm[resetNode].find(
                                           pair(key[idx][i], idx)) !=
                                       alarm[resetNode].end());
                                alarm[resetNode].erase(pair(key[idx][i], idx));
                            } else {
                                alarm[node].erase(it);
                            }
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

                                installAdded[resetNode] = added[resetNode];

                                alarm[resetNode].emplace(value, idx);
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