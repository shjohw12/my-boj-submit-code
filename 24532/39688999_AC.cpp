// #pragma GCC optimize("Ofast")
// #pragma GCC target("sse,sse2,sse3,ssse3,sse4,avx,avx2")
#include<bits/stdc++.h>
// #include<ext/pb_ds/assoc_container.hpp>
// #include<ext/pb_ds/tree_policy.hpp>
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









const int MAXN = 100100;

const array<int, 20> Z = { 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0 };

array<int, 20> operator+(array<int, 20> L, array<int, 20> R) {
    for (int i = 0; i < 20; i++) {
        L[i] += R[i];
    }
    return L;
}


vector<pi> adj[100100];
int in[100100];
int inv[100100];
int sub[100100];
int myw[100100];
int parw[100100];
int num = 0;


void dfs(int cur) {
    ++num;
    in[cur] = num;
    inv[num] = cur;
    sub[cur] = 1;
    for (auto [nxt, w] : adj[cur]) {
        if (in[nxt] == 0) {
            parw[nxt] = w;
            myw[nxt] = myw[cur] ^ w;
            dfs(nxt);
            sub[cur] += sub[nxt];
        }
    }
}

struct SEG {
    int st, en, le, ri;
    int val;
    // array<int, 20> val;
    // vector<int> A, lazy;
    array<int, 20> A[MAXN * 4];
    array<bool, 20> lazy[MAXN * 4];

    // void init(int st, int en) {
    //     if (st > en) {
    //         return;
    //     }
    //     this->st = st, this->en = en;

    //     // A.resize((en - st + 1) * 4 + 5);
    //     // lazy.resize((en - st + 1) * 4 + 5);

    //     // fill(all(A), 0);
    //     // fill(all(lazy), 0);
    // }

    void init(int st, int en, auto origin) {
        if (st > en) {
            return;
        }
        this->st = st, this->en = en;

        init(1, st, en, origin);
    }

    void init(int nidx, int st, int en, auto origin) {
        if (st == en) {
            for (int i = 0; i < 20; i++) {
                A[nidx][i] = origin[inv[st]] >> i & 1;
            }
            return;
        }
        int mid = (st + en) >> 1;

        init(nidx << 1, st, mid, origin);
        init(nidx << 1 | 1, mid + 1, en, origin);

        A[nidx] = A[nidx << 1] + A[nidx << 1 | 1];
        // A[nidx] = min(A[nidx << 1], A[nidx << 1 | 1]);
        // A[nidx] = max(A[nidx << 1], A[nidx << 1 | 1]);
    }

    void prop(int nidx, int st, int en) {
        for (int i = 0; i < 20; i++) {
            if (lazy[nidx][i] == 0) {
                continue;
            }

            A[nidx][i] = en - st + 1 - A[nidx][i];

            if (st != en) {
                lazy[nidx << 1][i] ^= true;
                lazy[nidx << 1 | 1][i] ^= true;
                // lazy[nidx << 1] = lazy[nidx];
                // lazy[nidx << 1 | 1] = lazy[nidx];
            }

            lazy[nidx][i] = false;
        }

        // if (lazy[nidx] == 0) {
            // return;
        // }

        // A[nidx] += (en - st + 1) * lazy[nidx];
        // A[nidx] += lazy[nidx];
        // A[nidx] = lazy[nidx];
    }

    array<int, 20> solve(int le, int ri) {
        this->le = le, this->ri = ri;
        return solve(1, st, en);
    }

    array<int, 20> solve(int nidx, int st, int en) {
        prop(nidx, st, en);
        if (st > ri || en < le || le > ri) {
            return Z;
            // return inf;
            // return minf;
        }
        if (le <= st && en <= ri) {
            return A[nidx];
        }
        int mid = (st + en) >> 1;

        return solve(nidx << 1, st, mid) + solve(nidx << 1 | 1, mid + 1, en);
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
            for (int i = 0; i < 20; i++) {
                if (val >> i & 1) {
                    A[nidx][i] = en - st + 1 - A[nidx][i];

                    if (st != en) {
                        lazy[nidx << 1][i] ^= true;
                        lazy[nidx << 1 | 1][i] ^= true;
                    }
                }
            }
            return;
        }

        int mid = (st + en) >> 1;

        _update(nidx << 1, st, mid);
        _update(nidx << 1 | 1, mid + 1, en);

        A[nidx] = A[nidx << 1] + A[nidx << 1 | 1];
        // A[nidx] = min(A[nidx << 1], A[nidx << 1 | 1]);
        // A[nidx] = max(A[nidx << 1], A[nidx << 1 | 1]);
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

    //     if (A[nidx << 1] >= k) {
    //         return find_kth(nidx << 1, st, mid);
    //     }

    //     k -= A[nidx << 1];
    //     return find_kth(nidx << 1 | 1, mid + 1, en);
    // }
} seg;








signed main() {
#ifdef LOCAL
    freopen("debug.txt", "w", stderr);
    freopen("output.txt", "w", stdout);
#endif
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout << fixed << setprecision(20);





    int n; cin >> n;
    for (int i = 1; i < n; i++) {
        int a, b, c; cin >> a >> b >> c;
        adj[a].emplace_back(b, c);
        adj[b].emplace_back(a, c);
    }

    dfs(1);

    seg.init(1, num, myw);


    int Q; cin >> Q;
    while (Q--) {
        int t; cin >> t;
        int x, y; cin >> x >> y;
        if (t == 1) {
            int val = parw[x] ^ y;
            parw[x] = y;

            // in[x], in[x] + sub[x] - 1

            seg.update(in[x], in[x] + sub[x] - 1, val);
        }
        else {
            array<int, 20> X = seg.solve(in[x], in[x] + sub[x] - 1);
            array<int, 20> Y = seg.solve(in[y], in[y] + sub[y] - 1);

            debug(X);
            debug(Y);

            long long res = 0;

            for (int i = 0; i < 20; i++) {
                res += (1 << i) * (X[i] * ll(sub[y] - Y[i]) + ll(sub[x] - X[i]) * Y[i]);
            }

            cout << res << '\n';
        }
    }























    return 0;
}