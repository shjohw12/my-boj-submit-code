#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

#ifdef LOCAL
ostream &operator<<(ostream &os, pair<auto, auto> v) {
    os << v.first << ' ' << v.second;
    return os;
}
ostream &operator<<(ostream &os, tuple<auto, auto, auto> v) {
    os << get<0>(v) << ' ' << get<1>(v) << ' ' << get<2>(v);
    return os;
}
ostream &operator<<(ostream &os, tuple<auto, auto, auto, auto> v) {
    os << get<0>(v) << ' ' << get<1>(v) << ' ' << get<2>(v) << ' ' << get<3>(v);
    return os;
}
ostream &operator<<(ostream &os, tuple<auto, auto, auto, auto, auto> v) {
    os << get<0>(v) << ' ' << get<1>(v) << ' ' << get<2>(v) << ' ' << get<3>(v) << ' ' << get<4>(v);
    return os;
}
ostream &operator<<(ostream &os, vector<auto> v) {
    bool flag = false;
    for (auto x : v) {
        if (flag) {
            os << ' ';
        }
        flag = true;
        os << x;
    }
    return os;
}
ostream &operator<<(ostream &os, deque<auto> v) {
    bool flag = false;
    for (auto x : v) {
        if (flag) {
            os << ' ';
        }
        flag = true;
        os << x;
    }
    return os;
}
ostream &operator<<(ostream &os, list<auto> v) {
    bool flag = false;
    for (auto x : v) {
        if (flag) {
            os << ' ';
        }
        flag = true;
        os << x;
    }
    return os;
}
ostream &operator<<(ostream &os, set<auto> v) {
    bool flag = false;
    for (auto x : v) {
        if (flag) {
            os << ' ';
        }
        flag = true;
        os << x;
    }
    return os;
}
ostream &operator<<(ostream &os, set<auto, auto> v) {
    bool flag = false;
    for (auto x : v) {
        if (flag) {
            os << ' ';
        }
        flag = true;
        os << x;
    }
    return os;
}
ostream &operator<<(ostream &os, multiset<auto> v) {
    bool flag = false;
    for (auto x : v) {
        if (flag) {
            os << ' ';
        }
        flag = true;
        os << x;
    }
    return os;
}
ostream &operator<<(ostream &os, multiset<auto, auto> v) {
    bool flag = false;
    for (auto x : v) {
        if (flag) {
            os << ' ';
        }
        flag = true;
        os << x;
    }
    return os;
}
ostream &operator<<(ostream &os, map<auto, auto> v) {
    bool flag = false;
    for (auto [x, y] : v) {
        if (flag) {
            os << ", ";
        }
        flag = true;
        os << x << ": " << y;
    }
    return os;
}
ostream &operator<<(ostream &os, map<auto, auto, auto> v) {
    bool flag = false;
    for (auto [x, y] : v) {
        if (flag) {
            os << ", ";
        }
        flag = true;
        os << x << ": " << y;
    }
    return os;
}
ostream &operator<<(ostream &os, unordered_set<auto> v) {
    bool flag = false;
    for (auto x : v) {
        if (flag) {
            os << ' ';
        }
        flag = true;
        os << x;
    }
    return os;
}
ostream &operator<<(ostream &os, unordered_multiset<auto> v) {
    bool flag = false;
    for (auto x : v) {
        if (flag) {
            os << ' ';
        }
        flag = true;
        os << x;
    }
    return os;
}
ostream &operator<<(ostream &os, unordered_map<auto, auto> v) {
    bool flag = false;
    for (auto [x, y] : v) {
        if (flag) {
            os << ", ";
        }
        flag = true;
        os << x << ": " << y;
    }
    return os;
}
ostream &operator<<(ostream &os, stack<auto> v) {
    bool flag = false;
    while (sz(v)) {
        if (flag) {
            os << ' ';
        }
        flag = true;
        os << v.top();
        v.pop();
    }
    return os;
}
ostream &operator<<(ostream &os, queue<auto> v) {
    bool flag = false;
    while (sz(v)) {
        if (flag) {
            os << ' ';
        }
        flag = true;
        os << v.front();
        v.pop();
    }
    return os;
}
ostream &operator<<(ostream &os, priority_queue<auto> v) {
    bool flag = false;
    while (sz(v)) {
        if (flag) {
            os << ' ';
        }
        flag = true;
        os << v.top();
        v.pop();
    }
    return os;
}
ostream &operator<<(ostream &os, priority_queue<auto, auto, auto> v) {
    bool flag = false;
    while (sz(v)) {
        if (flag) {
            os << ' ';
        }
        flag = true;
        os << v.top();
        v.pop();
    }
    return os;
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






struct SEG {
    int st, en, le, ri, val, k;
    vector<int> A, lazy;

    SEG(int st, int en) : st(st), en(en), A((en - st + 1) * 4 + 5), lazy((en - st + 1) * 4 + 5) {}

    // SEG(int st, int en, auto origin) : st(st), en(en), A((en - st + 1) * 4 + 5), lazy((en - st + 1) * 4 + 5) {
    //     init(1, st, en, origin);
    // }

    // void init(int st, int en) {
    //     this->st = st, this->en = en;
    //     A.resize((en - st + 1) * 4 + 5);
    //     lazy.resize((en - st + 1) * 4 + 5);
    // }

    // void init(int st, int en, auto origin) {
    //     this->st = st, this->en = en;
    //     A.resize((en - st + 1) * 4 + 5);
    //     lazy.resize((en - st + 1) * 4 + 5);

    //     init(1, st, en, origin);
    // }

    // void init(int nidx, int st, int en, auto origin) {
    //     if (st == en) {
    //         A[nidx] = origin[st];
    //         return;
    //     }
    //     int mid = (st + en) >> 1;

    //     init(nidx << 1, st, mid, origin);
    //     init(nidx << 1 | 1, mid + 1, en, origin);

    //     A[nidx] = A[nidx << 1] + A[nidx << 1 | 1];
    //     // A[nidx] = min(A[nidx << 1], A[nidx << 1 | 1]);
    //     // A[nidx] = max(A[nidx << 1], A[nidx << 1 | 1]);
    // }

    void prop(int nidx, int st, int en) {
        if (lazy[nidx] == 0) {
            return;
        }

        // A[nidx] += (en - st + 1) * lazy[nidx];
        A[nidx] += lazy[nidx];
        // A[nidx] = lazy[nidx];

        if (st != en) {
            lazy[nidx << 1] += lazy[nidx];
            lazy[nidx << 1 | 1] += lazy[nidx];
            // lazy[nidx << 1] = lazy[nidx];
            // lazy[nidx << 1 | 1] = lazy[nidx];
        }

        lazy[nidx] = 0;
    }

    int solve(int le, int ri) {
        this->le = le, this->ri = ri;
        return solve(1, st, en);
    }

    int solve(int nidx, int st, int en) {
        prop(nidx, st, en);
        if (st > ri || en < le || le > ri) {
            // return 0;
            // return inf;
            return minf;
        }
        if (le <= st && en <= ri) {
            return A[nidx];
        }
        int mid = (st + en) >> 1;
        // return solve(nidx << 1, st, mid) + solve(nidx << 1 | 1, mid + 1, en);
        // return min(solve(nidx << 1, st, mid), solve(nidx << 1 | 1, mid + 1, en));
        return max(solve(nidx << 1, st, mid), solve(nidx << 1 | 1, mid + 1, en));
    }

    void update(int le, int ri, int val) {
        this->le = le, this->ri = ri, this->val = val;
        _update(1, st, en);
    }

    void _update(int nidx, int st, int en) {
        // debug(nidx, st, en);
        prop(nidx, st, en);
        if (st > ri || en < le || le > ri) {
            return;
        }
        if (le <= st && en <= ri) {
            // A[nidx] += (en - st + 1) * val;
            A[nidx] += val;
            // A[nidx] = val;

            if (st != en) {
                lazy[nidx << 1] += val;
                lazy[nidx << 1 | 1] += val;
                // lazy[nidx << 1] = val;
                // lazy[nidx << 1 | 1] = val;
            }
            return;
        }

        int mid = (st + en) >> 1;

        _update(nidx << 1, st, mid);
        _update(nidx << 1 | 1, mid + 1, en);

        // A[nidx] = A[nidx << 1] + A[nidx << 1 | 1];
        // A[nidx] = min(A[nidx << 1], A[nidx << 1 | 1]);
        A[nidx] = max(A[nidx << 1], A[nidx << 1 | 1]);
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
};













signed main() {
#ifdef LOCAL
    freopen("debug.txt", "w", stderr);
    freopen("output.txt", "w", stdout);
    cerr << fixed << setprecision(20);
#endif
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout << fixed << setprecision(20);




    int n; cin >> n;
    vector<tuple<int, int, int, int>> A(n);
    for (int i = 0; i < n; i++) {
        auto &[d, idx, e, f] = A[i];
        cin >> d >> e >> f;
        idx = i;
    }

    sort(all(A));

    debug(A);

    vector<int> inv(n);
    for (int i = 0; i < n; i++) {
        auto [d, idx, e, f] = A[i];
        inv[idx] = i;
    }

    debug(inv);

    // debug("HI");

    SEG tree(0, n - 1);

    for (int i = 0, E = 0, F = 0; i < n; i++) {
        auto [d, idx, e, f] = A[i];
        E += e;
        if (i != 0) {
            F -= get<3>(A[i - 1]);
        }
        debug(e, f);
        debug(E, F);
        tree.update(i, i, E + F);
    }

    for (int i = 0; i < n; i++) {
        debug(i, tree.solve(i, i));
    }


    // debug("HI");

    int Q; cin >> Q;
    while (Q--) {
        // debug(Q);

        if (Q == 0) {
            for (int i = 0; i < n; i++) {
                debug(i, tree.solve(i, i));
            }
        }

        // for (int i = 0; i < n; i++) {
        //     debug(i, tree.solve(i, i));
        // }


        int t; cin >> t;


        if (t == 1) {
            int c, l, r; cin >> c >> l >> r;
            int L = lower_bound(all(A), tuple(l, minf, minf, minf)) - A.begin();
            int R = lower_bound(all(A), tuple(r, inf, inf, inf)) - A.begin() - 1;
            // if (Q == 0) {
                // debug(L, R);
            // }
            debug(L, R);

            // for (int i = L; i <= R; i++) {
                // debug(i, tree.solve(i, i));
            // }

            if (L <= R) {
                int ret = tree.solve(L, R);

                int mi = L == 0 ? 0 : tree.solve(L - 1, L - 1) - get<3>(A[L - 1]);

                ret -= mi;

                debug(ret);

                if (c >= ret) {
                    cout << 1 << ' ';
                    ret = tree.solve(R, R) - mi - get<3>(A[R]);
                    ret = c - ret;
                    cout << ret << '\n';
                }
                else {
                    cout << -1 << '\n';
                }


            }
            else {
                cout << -1 << '\n';
            }
        }
        else if (t == 2) {
            int x, v; cin >> x >> v;
            --x;
            x = inv[x];
            debug(x);
            auto &[_, __, e, ___] = A[x];

            int delta = v - e;

            e = v;

            tree.update(x, n - 1, delta);
        }
        else if (t == 3) {
            int x, v; cin >> x >> v;
            --x;
            x = inv[x];
            debug(x);
            auto &[_, __, ___, f] = A[x];

            int delta = v - f;

            f = v;

            tree.update(x + 1, n - 1, -delta);
        }
        else {
            throw;
        }
    }






















    return 0;
}