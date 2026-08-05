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
// const int inf = 0x3f3f3f3f3f3f3f3f;
// const int minf = 0xc0c0c0c0c0c0c0c0;
const int inf = 1e12;
const int minf = -1e12;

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









struct Node {
    int ans, mn, mx, rlmax, lrmax;
    Node(int ans = minf, int mn = inf, int mx = minf, int rlmax = minf, int lrmax = minf) : ans(ans), mn(mn), mx(mx), rlmax(rlmax), lrmax(lrmax) {}
};




template<typename T>
struct Seg {
    int st, en, le, ri, idx, k;
    int val;
    T id;
    // T id, val;
    vector<T> node;

    T merge(T L, T R) {
        Node ret;
        ret.mn = min(L.mn, R.mn);
        ret.mx = max(L.mx, R.mx);
        ret.rlmax = max({ L.rlmax, R.rlmax, R.mx - L.mn });
        ret.lrmax = max({ L.lrmax, R.lrmax, L.mx - R.mn });
        ret.ans = max(L.ans, R.ans);
        ret.ans = max(ret.ans, R.lrmax - L.mn);
        ret.ans = max(ret.ans, L.rlmax - R.mn);
        return ret;
        // return L + R;
        // return min(L, R);
        // return max(L, R);
    }

    void init(int st, int en, T id) {
        this->st = st, this->en = en;
        this->id = id;
        node.resize(4 * (en - st + 1));
        fill(all(node), id);
    }

    void init(int st, int en, auto origin, T id) {
        this->st = st, this->en = en;
        this->id = id;
        node.resize(4 * (en - st + 1));
        _init(1, st, en, origin);
    }

    void _init(int nidx, int st, int en, auto origin) {
        debug(nidx);
        if (st == en) {
            node[nidx] = Node(minf, origin[st], origin[st], minf, minf);
            // node[nidx] = origin[st];
            debug(nidx);
            return;
        }
        int mid = (st + en) >> 1;
        _init(nidx << 1, st, mid, origin);
        _init(nidx << 1 | 1, mid + 1, en, origin);
        node[nidx] = merge(node[nidx << 1], node[nidx << 1 | 1]);
        debug(nidx);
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

    void update(int idx, int val) {
        this->idx = idx;
        this->val = val;
        update(1, st, en);
    }

    void update(int nidx, int st, int en) {
        if (st == en) {
            node[nidx] = Node(minf, val, val, minf, minf);
            // node[nidx] = val;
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






    int n, Q; cin >> n >> Q;
    vector<int> a(n);
    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }

    Seg<Node> seg;
    seg.init(0, n - 1, a.begin(), Node());



    while (Q--) {
        int t, x, y; cin >> t >> x >> y;
        if (t == 1) {
            --x;
            seg.update(x, y);
        }
        else {
            --x, --y;
            cout << seg.solve(x, y).ans << '\n';
        }











    }



    Node r = seg.solve(2, 4);
    debug(r.ans, r.mn, r.mx, r.lrmax, r.rlmax);


















    return 0;
}