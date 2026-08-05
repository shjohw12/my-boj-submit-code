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














struct Line {
    int i, j, dx, dy;
    Line(int i, int j, pi p, pi q) : i(i), j(j), dx(q.first - p.first), dy(q.second - p.second) {}

    bool operator<(Line O) const {
        int L = dy * O.dx;
        int R = dx * O.dy;
        return tuple(L, i, j) < tuple(R, O.i, O.j);
    }

    bool operator==(Line O) const {
        return dy * O.dx == dx * O.dy;
    }
};

struct Node {
    int lmax, rmax, ans, ahen;
    Node(int lmax = minf, int rmax = minf, int ans = minf, int ahen = 0) : lmax(lmax), rmax(rmax), ans(ans), ahen(ahen) {}
};



template<typename T>
struct Seg {
    int st, en, le, ri, idx, k;
    T id, val;
    vector<T> node;

    T merge(T L, T R) {
        Node ret;
        ret.lmax = max(L.lmax, L.ahen + R.lmax);
        ret.rmax = max(R.rmax, R.ahen + L.rmax);
        ret.ans = max(L.ans, R.ans);
        ret.ans = max(ret.ans, L.rmax + R.lmax);
        ret.ahen = L.ahen + R.ahen;
        return ret;
    }

    void init(int st, int en, T id) {
        this->st = st, this->en = en;
        this->id = id;
        int n = en - st + 1;
        n = 1 << (1 + __lg(n) + !!(n & (n - 1)));
        node.resize(n);
        fill(all(node), id);
    }

    void init(int st, int en, auto origin, T id) {
        this->st = st, this->en = en;
        this->id = id;
        int n = en - st + 1;
        n = 1 << (1 + __lg(n) + !!(n & (n - 1)));
        node.resize(n);
        _init(1, st, en, origin);
    }

    void _init(int nidx, int st, int en, auto origin) {
        if (st == en) {
            node[nidx] = origin[st];
            return;
        }
        int mid = (st + en) >> 1;
        _init(nidx << 1, st, mid, origin);
        _init(nidx << 1 | 1, mid + 1, en, origin);
        node[nidx] = merge(node[nidx << 1], node[nidx << 1 | 1]);
    }

    T solve(int le, int ri) {
        this->le = le, this->ri = ri;
        return solve(1, st, en);
    }

    T solve(int nidx, int st, int en) {
        if (st > ri || en < le || le > ri) {
            return id;
        }
        if (le <= st && en <= ri) {
            return node[nidx];
        }
        int mid = (st + en) >> 1;
        return merge(solve(nidx << 1, st, mid), solve(nidx << 1 | 1, mid + 1, en));
    }

    void update(int idx, T val) {
        this->idx = idx, this->val = val;
        update(1, st, en);
    }

    void update(int nidx, int st, int en) {
        if (st == en) {
            node[nidx] = val;
            // node[nidx] = merge(node[nidx], val);
            return;
        }
        int mid = (st + en) >> 1;
        if (idx <= mid) {
            update(nidx << 1, st, mid);
        }
        else {
            update(nidx << 1 | 1, mid + 1, en);
        }
        node[nidx] = merge(node[nidx << 1], node[nidx << 1 | 1]);
    }

    // int find_kth(int k) {
    //     this->k = k;
    //     return find_kth(1, st, en);
    // }

    // int find_kth(int nidx, int st, int en) {
    //     if (st == en) {
    //         return st;
    //     }
    //     int mid = (st + en) >> 1;
    //     if (node[nidx << 1] >= k) {
    //         return find_kth(nidx << 1, st, mid);
    //     }
    //     k -= node[nidx << 1];
    //     return find_kth(nidx << 1 | 1, mid + 1, en);
    // }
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
    vector<pair<pi, int>> points(n);

    int res = 0;
    for (int i = 0; i < n; i++) {
        cin >> points[i].first.first >> points[i].first.second >> points[i].second;
        res = max(res, points[i].second);
    }

    sort(all(points));

    Seg<Node> seg;
    seg.init(0, n - 1, Node());

    for (int i = 0; i < n; i++) {
        seg.update(i, Node(points[i].second, points[i].second, points[i].second, points[i].second));
    }

    vector<int> pos(n);
    iota(all(pos), 0);

    vector<Line> lines;
    lines.reserve(n * n / 2);

    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            lines.emplace_back(i, j, points[i].first, points[j].first);
        }
    }


    sort(all(lines));



    for (int i = 0; i < sz(lines);) {
        int j = i;
        while (j + 1 < sz(lines) && lines[i] == lines[j + 1]) {
            ++j;
        }

        for (int it = i; it <= j; it++) {
            int x = lines[it].i;
            int y = lines[it].j;

            Node xx = seg.solve(pos[x], pos[x]);
            Node yy = seg.solve(pos[y], pos[y]);

            seg.update(pos[x], yy);
            seg.update(pos[y], xx);

            swap(pos[x], pos[y]);
        }



        res = max(res, seg.solve(0, n - 1).ans);


        i = j + 1;
    }



    cout << res << '\n';























    return 0;
}