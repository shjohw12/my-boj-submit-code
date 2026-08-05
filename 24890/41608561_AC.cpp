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














struct Node {
    int ans, lmost, rmost;
    Node(int ans = 0, int lmost = 0, int rmost = 0) : ans(ans), lmost(lmost), rmost(rmost) {}
};







int A[200200];
Node B[4 * 200200];

Node merge(Node L, Node R) {
    Node ret;

    if (L.ans == -1) {
        ret = R;
    }
    else if (R.ans == -1) {
        ret = L;
    }
    else {
        ret.ans = max(L.ans, R.ans);
        if (L.rmost != 0 && R.lmost != 0) {
            ret.ans = max(ret.ans, abs(L.rmost - R.lmost));
        }
        ret.lmost = L.lmost == 0 ? R.lmost : L.lmost;
        ret.rmost = R.rmost == 0 ? L.rmost : R.rmost;
    }


    return ret;
}

void init(int nidx, int st, int en) {
    if (st == en) {
        B[nidx] = Node(0, A[st], A[st]);
        return;
    }
    int mid = (st + en) / 2;

    init(nidx * 2, st, mid);
    init(nidx * 2 + 1, mid + 1, en);
    B[nidx] = merge(B[nidx * 2], B[nidx * 2 + 1]);
    debug(st, en, B[nidx].ans, B[nidx].lmost, B[nidx].rmost);
}








template<typename T, typename U>
struct Seg {
    int st, en, le, ri, k;
    T id;
    U lazy_id, val;
    vector<T> node;
    vector<U> lazy;

    T merge(T l, T r) {
        Node my;

        Node L = l.first;
        Node R = r.first;

        Node ret;

        if (L.ans == -1) {
            ret = R;
        }
        else if (R.ans == -1) {
            ret = L;
        }
        else {
            ret.ans = max(L.ans, R.ans);
            if (L.rmost != 0 && R.lmost != 0) {
                ret.ans = max(ret.ans, abs(L.rmost - R.lmost));
            }
            ret.lmost = L.lmost == 0 ? R.lmost : L.lmost;
            ret.rmost = R.rmost == 0 ? L.rmost : R.rmost;
        }

        my = ret;

        L = l.second;
        R = r.second;

        if (L.ans == -1) {
            ret = R;
        }
        else if (R.ans == -1) {
            ret = L;
        }
        else {
            ret.ans = max(L.ans, R.ans);
            if (L.rmost != 0 && R.lmost != 0) {
                ret.ans = max(ret.ans, abs(L.rmost - R.lmost));
            }
            ret.lmost = L.lmost == 0 ? R.lmost : L.lmost;
            ret.rmost = R.rmost == 0 ? L.rmost : R.rmost;
        }

        return pair(my, ret);
    }

    void to_lazy(int nidx, int st, int en, U val) {
        if (val & 2) {
            lazy[nidx << 1] = val;
            lazy[nidx << 1 | 1] = val;

        }
        else if (val & 1) {
            lazy[nidx << 1] ^= 1;
            lazy[nidx << 1 | 1] ^= 1;
        }
        // lazy[nidx << 1] += val;
        // lazy[nidx << 1 | 1] += val;
    }

    void to_node(int nidx, int st, int en, U val) {
        if (val & 2) {
            node[nidx].first = B[nidx];
            node[nidx].second = Node(0, 0, 0);
        }
        if (val & 1) {
            swap(node[nidx].first, node[nidx].second);
        }
        // node[nidx] += (en - st + 1) * val;
        // node[nidx] += val;
        // node[nidx] = val;
    }

    void init(int st, int en, T id, U lazy_id) {
        this->st = st, this->en = en;
        this->id = id;
        this->lazy_id = lazy_id;
        node.resize(4 * (en - st + 1));
        fill(all(node), id);
        lazy.resize(4 * (en - st + 1));
        fill(all(lazy), lazy_id);
    }

    void init(int st, int en, auto origin, T id, U lazy_id) {
        this->st = st, this->en = en;
        this->id = id;
        this->lazy_id = lazy_id;
        node.resize(4 * (en - st + 1));
        _init(1, st, en, origin);
        lazy.resize(4 * (en - st + 1));
        fill(all(lazy), lazy_id);
    }

    void _init(int nidx, int st, int en, auto origin) {
        if (st == en) {
            node[nidx] = pair(Node(0, origin[st], origin[st]), Node(0, 0, 0));
            // node[nidx] = origin[st];
            return;
        }
        int mid = (st + en) >> 1;
        _init(nidx << 1, st, mid, origin);
        _init(nidx << 1 | 1, mid + 1, en, origin);
        node[nidx] = merge(node[nidx << 1], node[nidx << 1 | 1]);
    }

    void prop(int nidx, int st, int en) {
        if (lazy[nidx] == lazy_id) {
            return;
        }
        to_node(nidx, st, en, lazy[nidx]);
        if (st != en) {
            to_lazy(nidx, st, en, lazy[nidx]);
        }
        lazy[nidx] = lazy_id;
    }

    T solve(int le, int ri) {
        this->le = le, this->ri = ri;
        return solve(1, st, en);
    }

    T solve(int nidx, int st, int en) {
        prop(nidx, st, en);
        if (st > ri || en < le || le > ri) {
            return id;
        }
        if (le <= st && en <= ri) {
            return node[nidx];
        }
        int mid = (st + en) >> 1;
        return merge(solve(nidx << 1, st, mid), solve(nidx << 1 | 1, mid + 1, en));
    }

    void update(int le, int ri, U val) {
        this->le = le, this->ri = ri;
        this->val = val;
        _update(1, st, en);
    }

    void _update(int nidx, int st, int en) {
        prop(nidx, st, en);
        if (st > ri || en < le || le > ri) {
            return;
        }
        if (le <= st && en <= ri) {
            to_node(nidx, st, en, val);
            if (st != en) {
                to_lazy(nidx, st, en, val);
            }
            return;
        }
        int mid = (st + en) >> 1;
        _update(nidx << 1, st, mid);
        _update(nidx << 1 | 1, mid + 1, en);
        node[nidx] = merge(node[nidx << 1], node[nidx << 1 | 1]);
    }

    // int find_kth(int k) {
    //     this->k = k;
    //     return find_kth(1, st, en);
    // }

    // int find_kth(int nidx, int st, int en) {
    //     prop(nidx, st, en);
    //     if (st == en) {
    //         return st;
    //     }
    //     int mid = (st + en) >> 1;
    //     prop(nidx << 1, st, mid);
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
    for (int i = 1; i <= n; i++) {
        cin >> A[i];
    }

    init(1, 1, n);


    cout << max(B[1].ans, abs(B[1].lmost - B[1].rmost)) << '\n';

    Seg<pair<Node, Node>, int> seg;
    seg.init(1, n, A, pair(Node(-1, 0, 0), Node(-1, 0, 0)), 0);



    while (Q--) {
        int t, l, r; cin >> t >> l >> r;

        pi lr[2];

        if (l <= r) {
            lr[0] = pi(l, r);
            lr[1].first = -1;
        }
        else {
            lr[0] = pi(1, r);
            lr[1] = pi(l, n);
        }

        for (int i = 0; i < 2; i++) {
            auto [l, r] = lr[i];
            if (l == -1) {
                continue;
            }

            if (t == 3) {
                seg.update(l, r, 1);
            }
            else if (t == 2) {
                seg.update(l, r, 2);
            }
            else if (t == 1) {
                seg.update(l, r, 3);
            }
            else {
                throw;
            }

        }

        auto [ans, lmost, rmost] = seg.solve(1, n).first;

        cout << max(ans, abs(lmost - rmost)) << '\n';


    }
























    return 0;
}