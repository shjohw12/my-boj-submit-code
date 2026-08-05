// #pragma GCC optimize("Ofast")
// #pragma GCC target("sse,sse2,sse3,ssse3,sse4,avx,avx2")
#include<bits/stdc++.h>
// #include<ext/pb_ds/assoc_container.hpp>
// #include<ext/pb_ds/tree_policy.hpp>
// #include<ext/rope>
// #define int ll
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













struct Query {
    int mid, le, ri, l, r, w, idx;
    bool operator<(Query O) const {
        return mid < O.mid;
    }
};


struct Node {
    int lmx, rmx, mx, num;
    Node(int lmx = 0, int rmx = 0, int mx = 0, int num = 1) : lmx(lmx), rmx(rmx), mx(mx), num(num) {}
};


template<typename T>
struct Seg {
    int st, en, le, ri, idx, k;
    T id, val;
    vector<T> node;

    T merge(T L, T R) {
        T ret = Node();
        ret.lmx = L.lmx + (L.lmx == L.num ? R.lmx : 0);
        ret.rmx = R.rmx + (R.rmx == R.num ? L.rmx : 0);
        ret.mx = max({ L.mx,R.mx, L.rmx + R.lmx });
        ret.num = L.num + R.num;
        return ret;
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
        init(1, st, en, origin);
    }

    void init(int nidx, int st, int en, auto origin) {
        if (st == en) {
            node[idx] = origin[st];
            return;
        }
        int mid = (st + en) >> 1;
        init(nidx << 1, st, mid, origin);
        init(nidx << 1 | 1, mid + 1, en, origin);
        node[idx] = merge(node[idx << 1], node[idx << 1 | 1]);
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
            // node[idx] = merge(node[idx], val);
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
    vector<int> a(n);
    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }

    int Q; cin >> Q;
    vector<Query> query(Q);
    for (int i = 0; i < Q; i++) {
        auto &[mid, le, ri, l, r, w, idx] = query[i];
        cin >> l >> r >> w;
        --l, --r;
        le = 0, ri = n - 1;
        mid = (le + ri) / 2;
        idx = i;
    }

    vector<pi> H(n);
    for (int i = 0; i < n; i++) {
        H[i] = pi(a[i], i);
    }

    sort(all(H), greater<pi>());

    vector<int> res(Q);

    Seg<Node> seg;

    while (sz(query)) {
        sort(all(query));

        vector<Query> query_nxt;
        seg.init(0, n - 1, Node());

        for (int i = 0, j = 0; i < n; i++) {
            auto [h, here] = H[i];
            seg.update(here, Node(1, 1, 1, 1));

            while (j < sz(query) && query[j].mid == i) {
                auto [mid, le, ri, l, r, w, idx] = query[j];

                if (seg.solve(l, r).mx >= w) {
                    res[idx] = h;
                    ri = mid - 1;
                    if (le <= ri) {
                        query_nxt.push_back({ (le + ri) / 2, le, ri, l, r, w, idx });
                    }
                }
                else {
                    le = mid + 1;
                    if (le <= ri) {
                        query_nxt.push_back({ (le + ri) / 2, le, ri, l, r, w, idx });
                    }
                }
                ++j;
            }

            if (j == sz(query)) {
                break;
            }
        }

        swap(query, query_nxt);
    }





    for (int i = 0; i < Q; i++) {
        cout << res[i] << '\n';
    }















    return 0;
}