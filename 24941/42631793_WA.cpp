// #pragma GCC optimize("Ofast")
// #pragma GCC target("sse,sse2,sse3,ssse3,sse4,avx,avx2")
#include<bits/stdc++.h>
// #include<ext/pb_ds/assoc_container.hpp>
// #include<ext/pb_ds/tree_policy.hpp>
// #include<ext/rope>
#define int ll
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
template<typename T, size_t N> struct tuplePrinter {
    static ostream &print(ostream &os, T t) { return tuplePrinter<T, N - 1>::print(os, t) << ' ' << get<N - 1>(t); }
};
template<typename T> struct tuplePrinter<T, 1> {
    static ostream &print(ostream &os, T t) { return os << get<0>(t); }
};
template<typename... args> ostream &print_tuple(ostream &os, tuple<args...> t) {
    return tuplePrinter<decltype(t), sizeof...(args)>::print(os << "(", t) << ")";
}
template<typename ...args> ostream &operator<<(ostream &os, const tuple<args...> t) {
    return print_tuple(os, t);
}
ostream &operator<<(ostream &os, priority_queue<auto, auto, auto> v) {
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














template<typename T>
struct Seg {
    int node_size, bias;
    T id;
    vector<T> node;

    T merge(T L, T R) {
        // return L + R;
        // return min(L, R);
        return max(L, R);
    }

    void init(int st, int en, T id) {
        node_size = en - st + 1;
        bias = -st;
        this->id = id;
        node.resize(2 * node_size);
        fill(all(node), id);
    }

    void init(int st, int en, auto origin, T id) {
        node_size = en - st + 1;
        bias = -st;
        this->id = id;
        node.resize(2 * node_size);
        for (int i = node_size, j = st; j <= en; i++, j++) {
            node[i] = origin[j];
        }
        for (int i = node_size - 1; i > 0; i--) {
            node[i] = merge(node[i << 1], node[i << 1 | 1]);
        }
    }

    T solve(int le, int ri) {
        T ret = id;
        for (le += node_size + bias, ri += node_size + bias; le <= ri; le >>= 1, ri >>= 1) {
            if (le & 1) {
                ret = merge(ret, node[le]);
                ++le;
            }
            if (~ri & 1) {
                ret = merge(ret, node[ri]);
                --ri;
            }
        }
        return ret;
    }

    void update(int idx, T val) {
        idx += node_size + bias;
        node[idx] = val;
        // node[idx] = merge(node[idx], val);
        for (idx >>= 1; idx > 0; idx >>= 1) {
            node[idx] = merge(node[idx << 1], node[idx << 1 | 1]);
        }
    }
};






signed main() {
#ifdef LOCAL
    freopen("debug.txt", "w", stderr);
    freopen("output.txt", "w", stdout);
#endif
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout << fixed << setprecision(20);







    int n; cin >> n;
    vector<int> a(n);

    vector<int> zip(n);

    for (int i = 0; i < n; i++) {
        cin >> a[i];

        zip[i] = a[i];
    }

    sort(all(zip));
    zip.erase(unique(all(zip)), zip.end());

    int Q; cin >> Q;
    vector<tuple<int, int, int>> query(Q);

    for (int i = 0; i < Q; i++) {
        int l, r; cin >> l >> r;
        --l, --r;
        query[i] = tuple(r, l, i);
    }

    sort(all(query));

    Seg<int> seg;
    seg.init(0, n - 1, 0);

    vector<int> res(Q);

    vector<int> lst(sz(zip), -1);
    vector<int> lstlst(sz(zip), -1);


    for (int i = 0, j = -1; i < Q; i++) {
        auto [r, l, idx] = query[i];

        while (j + 1 <= r) {
            ++j;
            int zipidx = lower_bound(all(zip), a[j]) - zip.begin();

            if (lst[zipidx] != -1) {
                if (lstlst[zipidx] != -1) {
                    seg.update(lstlst[zipidx], 0);
                }
                seg.update(lst[zipidx], j - lst[zipidx]);
            }

            lstlst[zipidx] = lst[zipidx];
            lst[zipidx] = j;
        }

        res[idx] = seg.solve(l, r);
    }


    for (int i = 0; i < Q; i++) {
        cout << (res[i] == 0 ? 0 : res[i] + 1) << '\n';
    }




















    return 0;
}