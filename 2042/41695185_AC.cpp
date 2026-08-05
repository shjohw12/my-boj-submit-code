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


const int MAXN = 20 * 100100;

struct Seg {
    int st, en, size, le, ri, idx, val, k;
    int node[MAXN];
    pi chd[MAXN];

    void init(int st, int en) {
        this->st = st, this->en = en;
        size = 1;
    }

    void update(int idx, int val) {
        this->idx = idx, this->val = val;
        update(0, st, en);
    }

    void update(int nidx, int st, int en) {
        if (st == en) {
            node[nidx] = val;
            // node[nidx] += val;
            return;
        }
        int mid = (st + en) >> 1;
        if (idx <= mid) {
            if (chd[nidx].first == 0) {
                chd[nidx].first = size++;
            }
            update(chd[nidx].first, st, mid);
        }
        else {
            if (chd[nidx].second == 0) {
                chd[nidx].second = size++;
            }
            update(chd[nidx].second, mid + 1, en);
        }
        int lidx = chd[nidx].first;
        int ridx = chd[nidx].second;
        node[nidx] = (lidx ? node[lidx] : 0) + (ridx ? node[ridx] : 0);
    }

    int solve(int le, int ri) {
        this->le = le, this->ri = ri;
        return solve(0, st, en);
    }

    int solve(int nidx, int st, int en) {
        if (st > ri || en < le || le > ri) {
            return 0;
        }
        if (le <= st && en <= ri) {
            return node[nidx];
        }
        int mid = (st + en) >> 1;
        int lidx = chd[nidx].first;
        int ridx = chd[nidx].second;
        return (lidx ? solve(lidx, st, mid) : 0) + (ridx ? solve(ridx, mid + 1, en) : 0);
    }

    int find_kth(int k) {
        this->k = k;
        return find_kth(0, st, en);
    }

    int find_kth(int nidx, int st, int en) {
        if (st == en) {
            return st;
        }
        int mid = (st + en) >> 1;
        int lidx = chd[nidx].first;
        if (lidx && node[lidx] >= k) {
            return find_kth(lidx, st, mid);
        }
        k -= lidx ? node[lidx] : 0;
        return find_kth(chd[nidx].second, mid + 1, en);
    }
} seg;










signed main() {
#ifdef LOCAL
    freopen("debug.txt", "w", stderr);
    freopen("output.txt", "w", stdout);
#endif
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout << fixed << setprecision(20);







    int n, m, k; cin >> n >> m >> k;
    m += k;

    seg.init(1, n);
    for (int i = 1; i <= n; i++) {
        int a; cin >> a;
        seg.update(i, a);
    }

    int c1 = 0, c2 = 0;

    while (m--) {
        int a, b, c; cin >> a >> b >> c;
        if (a == 1) {
            ++c1;
            seg.update(b, c);
        }
        else {
            ++c2;
            cout << seg.solve(b, c) << '\n';
        }
    }

    assert(c1 <= 10000 && c2 <= 10000);





















    return 0;
}