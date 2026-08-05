#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
#ifdef LOCAL
template<typename T1, typename T2>
ostream& operator<<(ostream& os, pair<T1, T2> p) {
    return os << '(' << p.first << ' ' << p.second << ')';
}
template<typename T, size_t N> struct tuplePrinter {
    static ostream& print(ostream& os, T t) { return tuplePrinter<T, N - 1>::print(os, t) << ' ' << get<N - 1>(t); }
};
template<typename T> struct tuplePrinter<T, 1> {
    static ostream& print(ostream& os, T t) { return os << get<0>(t); }
};
template<typename ...args> ostream& print_tuple(ostream& os, tuple<args...> t) {
    return tuplePrinter<decltype(t), sizeof...(args)>::print(os << '(', t) << ')';
}
template<typename ...args> ostream& operator<<(ostream& os, const tuple<args...> t) {
    return print_tuple(os, t);
}
template<typename T1, typename T2, typename T3>
ostream& operator<<(ostream& os, priority_queue<T1, T2, T3> v) {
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
template<typename C, typename T = typename enable_if<!is_same<C, string>::value, typename C::value_type>::type>
ostream& operator<<(ostream& os, C container) {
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
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;





















signed main() {
#ifdef LOCAL
    freopen("debug.txt", "w", stderr);
    freopen("output.txt", "w", stdout);
#endif
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout << fixed << setprecision(20);






    int n; cin >> n;
    vector<int> arr(n);
    for (auto& x : arr) {
        cin >> x;
        --x;
    }

    // idxs[i] = 음식 i를 파는 식당의 인덱스들
    vector<vector<int>> idxs(n);

    for (int i = 0; i < n; i++) {
        idxs[arr[i]].push_back(i);
    }

    for (int i = 0; i < n; i++) {
        if (sz(idxs[i]) > (n + 1) / 2) {
            cout << -1 << '\n';
            return 0;
        }

        reverse(all(idxs[i]));
    }


    // 세그의 인덱스에는 음식이 들어가고 값에는 그 음식을 파는 식당 인덱스의 최솟값이 들어감
    vector<int> tree(2 * n);

    for (int i = n, j = 0; i < 2 * n; i++, j++) {
        tree[i] = sz(idxs[j]) > 0 ? idxs[j].back() : inf;
    }
    for (int i = n - 1; i > 0; i--) {
        tree[i] = min(tree[i << 1], tree[i << 1 | 1]);
    }

    auto solve = [&](int le, int ri)->int {
        le += n, ri += n;

        int ret = inf;

        while (le <= ri) {
            if (le & 1) {
                ret = min(ret, tree[le]);
                ++le;
            }

            if (~ri & 1) {
                ret = min(ret, tree[ri]);
                --ri;
            }
            le >>= 1, ri >>= 1;
        }

        return ret;
    };

    auto update = [&](int idx, int val)->void {
        idx += n;
        tree[idx] = val;
        idx >>= 1;

        while (idx > 0) {
            tree[idx] = min(tree[idx << 1], tree[idx << 1 | 1]);
            idx >>= 1;
        }
    };


    using P = pair<int, int>;
    set<P, greater<P>> se;

    for (int i = 0; i < n; i++) {
        se.emplace(sz(idxs[i]), i);
    }

    vector<int> res(n);

    for (int i = 0; i < n; i++) {
        debug(idxs);

        int idx = i == 0 ? 0 : min(solve(0, arr[res[i - 1]] - 1), solve(arr[res[i - 1]] + 1, n - 1));
        debug(idx);

        // idx를 썼을 때, 조건을 만족하지 못하게 되는 경우 -> 가장 많이 남은 음식을 파는 식당의 인덱스를 써야함

        if (se.begin()->second != arr[idx] && se.begin()->first > (n - i) / 2) {
            debug("HI");debug(i);
            idx = idxs[se.begin()->second].back();
        }

        res[i] = idx;

        int food = arr[idx];

        // 벡터 업데이트
        idxs[food].pop_back();

        // 세그 업데이트
        update(food, idxs[food].empty() ? inf : idxs[food].back());

        // set 업데이트

        se.erase(pair(sz(idxs[food]) + 1, food));
        se.emplace(sz(idxs[food]), food);
    }


    for (auto x : res) {
        cout << x + 1 << ' ';
    }

    cout << '\n';














    return 0;
}