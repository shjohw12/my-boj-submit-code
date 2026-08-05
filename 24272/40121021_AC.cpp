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















vector<pi> adj[100100];
int in[100100];
int inv[100100];
int num = 0;
int lv[100100];
int sub[100100];
int myd[100100];

int jung[100100];
int yeok[100100];

int allyeok = 0;


void dfs(int cur, int p = -1) {
    ++num;
    in[cur] = num;
    inv[num] = cur;
    sub[cur] = 1;

    for (auto [nxt, d] : adj[cur]) {
        if (nxt != p) {
            lv[nxt] = lv[cur] + 1;
            jung[nxt] = jung[cur];
            yeok[nxt] = yeok[cur];
            if (d == 1) {
                jung[nxt]++;
            }
            if (d == -1) {
                allyeok++;
                yeok[nxt]++;
            }
            myd[nxt] = d;
            dfs(nxt, cur);
            sub[cur] += sub[nxt];
        }
    }
}


pi flip[100100];


template<typename T>
struct Seg {
    int st, en, le, ri, k, val;
    T I;
    int lazyI;
    vector<T> node;
    vector<int> lazy;

    T merge(T L, T R) {
        if (L.first == R.first) {
            return pi(L.first, L.second + R.second);
        }
        return L.first < R.first ? L : R;
        // return L + R;
        // return min(L, R);
        // return max(L, R);
    }

    void to_lazy(int nidx, int st, int en, int val) {
        lazy[nidx << 1] += val;
        lazy[nidx << 1 | 1] += val;
        // lazy[nidx << 1] = val;
        // lazy[nidx << 1 | 1] = val;
    }

    void to_node(int nidx, int st, int en, int val) {
        node[nidx].first += val;
        // node[nidx] += (en - st + 1) * val;
        // node[nidx] += val;
        // node[nidx] = val;
    }

    void init(int st, int en, T I, int lazyI) {
        this->st = st, this->en = en;
        this->I = I, this->lazyI = lazyI;
        node.resize((en - st + 1) * 4);
        fill(all(node), I);
        lazy.resize((en - st + 1) * 4);
        fill(all(node), lazyI);
    }

    void init(int st, int en, auto origin, T I, int lazyI) {
        debug(sizeof(origin));
        this->st = st, this->en = en;
        this->I = I, this->lazyI = lazyI;
        node.resize((en - st + 1) * 4);
        _init(1, st, en, origin);
        lazy.resize((en - st + 1) * 4);
        fill(all(lazy), lazyI);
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

    void prop(int nidx, int st, int en) {
        if (lazy[nidx] == lazyI) {
            return;
        }
        to_node(nidx, st, en, lazy[nidx]);
        if (st != en) {
            to_lazy(nidx, st, en, lazy[nidx]);
        }
        lazy[nidx] = lazyI;
    }

    T solve(int le, int ri) {
        this->le = le, this->ri = ri;
        return solve(1, st, en);
    }

    T solve(int nidx, int st, int en) {
        prop(nidx, st, en);
        if (st > ri || en < le || le > ri) {
            return I;
        }
        if (le <= st && en <= ri) {
            return node[nidx];
        }
        int mid = (st + en) >> 1;
        return merge(solve(nidx << 1, st, mid), solve(nidx << 1 | 1, mid + 1, en));
    }

    void update(int le, int ri, int val) {
        this->le = le, this->ri = ri, this->val = val;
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






    int n; cin >> n >> ws;
    for (int i = 1; i < n; i++) {
        string s;
        getline(cin, s);
        stringstream ss(s);
        int a, b;
        int d;
        for (int j = 0; j < 3; j++) {
            ss >> s;
            if (j == 0) {
                a = stoll(s);
            }
            else if (j == 2) {
                b = stoll(s);
            }
            else {
                if (s == "->") {
                    d = 1;
                }
                else if (s == "<-") {
                    d = -1;
                }
                else {
                    d = 0;
                }
            }
        }
        adj[a].emplace_back(b, d);
        adj[b].emplace_back(a, d * -1);
    }


    dfs(1);

    for (int i = 1; i <= n; i++) {
        flip[in[i]] = pi(jung[i] + allyeok - yeok[i], 1);
        debug(i, in[i], flip[in[i]]);
    }

    Seg<pi> seg;
    seg.init(1, n, flip, pi(inf, 0), 0);

    // debug(seg.solve(1, n));

    int Q; cin >> Q >> ws;
    while (Q--) {
        string s;
        getline(cin, s);
        stringstream ss(s);
        int a, b, d;

        for (int j = 0; j < 3; j++) {
            ss >> s;
            if (j == 0) {
                a = stoll(s);
            }
            else if (j == 2) {
                b = stoll(s);
            }
            else {
                if (s == "->") {
                    d = 1;
                }
                else if (s == "<-") {
                    d = -1;
                }
                else {
                    d = 0;
                }
            }
        }

        if (lv[a] > lv[b]) {
            d *= -1;
        }
        else {
            swap(a, b);
        }
        //
                // if (lv[b] > lv[a]) {
                    // swap(a, b);
                    // d *= -1;
                // }



        debug(a, b);


        // a의 서브트리
        int L = in[a];
        int R = in[a] + sub[a] - 1;

        debug(L, R);

        // +1
        if ((myd[a] == -1 || myd[a] == 0) && d == 1) {
            seg.update(L, R, 1);
        }
        // -1
        else if ((myd[a] == 1) && (d == -1 || d == 0)) {
            seg.update(L, R, -1);
        }


        array<pi, 2> LR;
        LR[0] = pi(1, L - 1);
        LR[1] = pi(R + 1, n);


        for (int tt = 0; tt < 2; tt++) {
            tie(L, R) = LR[tt];
            debug(L, R);


            // +1
            if ((myd[a] == 1 || myd[a] == 0) && d == -1) {
                seg.update(L, R, 1);
            }
            // -1
            else if (myd[a] == -1 && (d == 1 || d == 0)) {
                seg.update(L, R, -1);
            }
        }

        for (int i = 1; i <= n; i++) {
            debug(seg.solve(i, i));
        }

        auto [x, y] = seg.solve(1, n);

        if (x > 0) {
            cout << 0 << '\n';
        }
        else {
            cout << y << '\n';
        }









        myd[a] = d;
    }





















    return 0;
}