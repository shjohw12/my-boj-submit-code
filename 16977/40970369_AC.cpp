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











const int MAXN = 100100;


struct Node {
    int lmx, rmx, mx, num;
    Node(int lmx = 0, int rmx = 0, int mx = 0, int num = 1) :lmx(lmx), rmx(rmx), mx(mx), num(num) {}
};


struct Pst {
    // N = the number of trees
    // size = the number of nodes
    int st, en, N, size, le, ri, idx;
    Node node[20 * MAXN];
    pi chd[20 * MAXN];
    int root[MAXN];

    Node merge(Node L, Node R) {
        Node ret;
        ret.lmx = L.lmx + (L.lmx == L.num ? R.lmx : 0);
        ret.rmx = R.rmx + (R.rmx == R.num ? L.rmx : 0);
        ret.mx = max({ L.mx,R.mx,L.rmx + R.lmx });
        ret.num = L.num + R.num;
        return ret;
    }

    void init(int st, int en) {
        this->st = st, this->en = en;
        N = 0;
        size = 1;
        init(0, st, en);
    }

    void init(int nidx, int st, int en) {
        node[nidx] = Node();
        if (st == en) {
            return;
        }
        int mid = (st + en) >> 1;
        init(chd[nidx].first = size++, st, mid);
        init(chd[nidx].second = size++, mid + 1, en);
    }

    // copy k-th tree to make new tree
    void add(int k, int idx) {
        ++N;
        root[N] = size;
        node[size] = node[root[k]];
        chd[size] = chd[root[k]];
        this->idx = idx;
        update(size++, st, en);
    }

    void update(int nidx, int st, int en) {
        debug(nidx, st, en);
        if (st == en) {
            node[nidx] = Node(1, 1, 1, 1);
            // node[nidx].val = val;
            return;
        }
        int mid = (st + en) >> 1;
        if (idx <= mid) {
            int lidx = chd[nidx].first;
            chd[nidx].first = size;
            node[size] = node[lidx];
            chd[size] = chd[lidx];
            update(size++, st, mid);
        }
        else {
            int ridx = chd[nidx].second;
            chd[nidx].second = size;
            node[size] = node[ridx];
            chd[size] = chd[ridx];
            update(size++, mid + 1, en);
        }
        node[nidx] = merge(node[chd[nidx].first], node[chd[nidx].second]);
    }

    // k-th tree query
    Node solve(int k, int le, int ri) {
        this->le = le, this->ri = ri;
        return _solve(root[k], st, en);
    }

    Node _solve(int nidx, int st, int en) {
        if (st > ri || en < le || le > ri) {
            return Node();
        }
        if (le <= st && en <= ri) {
            return node[nidx];
        }
        int mid = (st + en) >> 1;
        return merge(_solve(chd[nidx].first, st, mid), _solve(chd[nidx].second, mid + 1, en));
    }

    // remove k trees most recently added
    void remove(int k) {
        size = root[N - k + 1];
        N -= k;
    }
} pst;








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
    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }
    vector<pi> H(n);
    for (int i = 0; i < n; i++) {
        H[i] = pi(a[i], i);
    }

    sort(all(H), greater<pi>());

    pst.init(0, n - 1);

    for (int i = 0; i < n; i++) {
        auto [h, idx] = H[i];
        pst.add(pst.N, idx);
    }

    debug(pst.solve(5, 0, 2).mx);

    int Q; cin >> Q;

    while (Q--) {
        int l, r, w; cin >> l >> r >> w;
        --l, --r;

        int res = -1;

        for (int le = 0, ri = n - 1; le <= ri;) {
            int mid = (le + ri) / 2;
            if (pst.solve(mid + 1, l, r).mx >= w) {
                res = H[mid].first;
                ri = mid - 1;
            }
            else {
                le = mid + 1;
            }
        }

        assert(res != -1);


        cout << res << '\n';
    }






















    return 0;
}