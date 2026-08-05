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

const int LOG = 30;
const int BAL = 20020;
const int JOO = 100100;

ll leftOil[BAL];
vector<int> myNodes[BAL];
vector<ll> key[BAL];
vector<ll> installAdded[BAL]; // 알람이 설치된 시점의 added

set<pair<ll, int>> alarm[4 * JOO];
ll added[4 * JOO];

int le, ri;

int leafIdx[JOO];

void getLeaf(int nidx, int st, int en) {
    if (st == en) {
        leafIdx[st] = nidx;
        return;
    }

    int mid = (st + en) >> 1;

    getLeaf(2 * nidx, st, mid);
    getLeaf(2 * nidx + 1, mid + 1, en);
}

void getRangeNodes(int nidx, int st, int en, vector<int> &ret) {
    if (st > ri || en < le || le > ri) {
        return;
    }

    if (le <= st && en <= ri) {
        ret.push_back(nidx);
        return;
    }

    int mid = (st + en) >> 1;

    getRangeNodes(2 * nidx, st, mid, ret);
    getRangeNodes(2 * nidx + 1, mid + 1, en, ret);
}

void getPointNodes(int x, vector<int> &ret) {
    x = leafIdx[x];

    while (x > 0) {
        ret.push_back(x);
        x >>= 1;
    }
};

void Main(int testCase) {
    //
    int n, Q;
    cin >> n >> Q;

    getLeaf(1, 0, n - 1);

    for (int i = 0; i < BAL; i++) {
        myNodes[i].reserve(LOG);
        key[i].resize(LOG);
        installAdded[i].resize(LOG);
    }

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

            tie(le, ri) = pair(L, R);

            getRangeNodes(1, 0, n - 1, myNodes[balIdx]);

            int K = myNodes[balIdx].size();

            assert(K <= LOG);

            for (int i = 0; i < K; i++) {
                auto node = myNodes[balIdx][i];
                ll value = added[node] + (T + K - 1) / K;
                installAdded[balIdx][i] = added[node];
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

            assert(nodes.size() <= 15);

            res.clear();

            for (auto node : nodes) {
                added[node] += C;

                while (alarm[node].begin() != alarm[node].end()) {
                    auto it = alarm[node].begin();

                    if (it->first <= added[node]) {
                        auto idx = it->second;

                        auto &resetNodes = myNodes[idx];

                        ll add = 0;

                        for (int i = 0; i < resetNodes.size(); i++) {
                            auto resetNode = resetNodes[i];

                            add += added[resetNode] - installAdded[idx][i];

                            if (resetNode != node) {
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

                                installAdded[idx][i] = added[resetNode];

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