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
    os << '(' << v.first << ' ' << v.second << ')';
    return os;
}
ostream &operator<<(ostream &os, tuple<auto, auto, auto> v) {
    os << '(' << get<0>(v) << ' ' << get<1>(v) << ' ' << get<2>(v) << ')';
    return os;
}
ostream &operator<<(ostream &os, tuple<auto, auto, auto, auto> v) {
    os << '(' << get<0>(v) << ' ' << get<1>(v) << ' ' << get<2>(v) << ' ' << get<3>(v) << ')';
    return os;
}
ostream &operator<<(ostream &os, tuple<auto, auto, auto, auto, auto> v) {
    os << '(' << get<0>(v) << ' ' << get<1>(v) << ' ' << get<2>(v) << ' ' << get<3>(v) << ' ' << get<4>(v) << ')';
    return os;
}
ostream &operator<<(ostream &os, vector<auto> v) {
    bool flag = false;
    os << '[';
    for (auto x : v) {
        if (flag) {
            os << ' ';
        }
        flag = true;
        os << x;
    }
    os << ']';
    return os;
}
ostream &operator<<(ostream &os, deque<auto> v) {
    bool flag = false;
    os << '[';
    for (auto x : v) {
        if (flag) {
            os << ' ';
        }
        flag = true;
        os << x;
    }
    os << ']';
    return os;
}
ostream &operator<<(ostream &os, list<auto> v) {
    bool flag = false;
    os << '[';
    for (auto x : v) {
        if (flag) {
            os << ' ';
        }
        flag = true;
        os << x;
    }
    os << ']';
    return os;
}
ostream &operator<<(ostream &os, set<auto> v) {
    bool flag = false;
    os << '[';
    for (auto x : v) {
        if (flag) {
            os << ' ';
        }
        flag = true;
        os << x;
    }
    os << ']';
    return os;
}
ostream &operator<<(ostream &os, set<auto, auto> v) {
    bool flag = false;
    os << '[';
    for (auto x : v) {
        if (flag) {
            os << ' ';
        }
        flag = true;
        os << x;
    }
    os << ']';
    return os;
}
ostream &operator<<(ostream &os, multiset<auto> v) {
    bool flag = false;
    os << '[';
    for (auto x : v) {
        if (flag) {
            os << ' ';
        }
        flag = true;
        os << x;
    }
    os << ']';
    return os;
}
ostream &operator<<(ostream &os, multiset<auto, auto> v) {
    bool flag = false;
    os << '[';
    for (auto x : v) {
        if (flag) {
            os << ' ';
        }
        flag = true;
        os << x;
    }
    os << ']';
    return os;
}
ostream &operator<<(ostream &os, map<auto, auto> v) {
    bool flag = false;
    os << '[';
    for (auto [x, y] : v) {
        if (flag) {
            os << ", ";
        }
        flag = true;
        os << x << ": " << y;
    }
    os << ']';
    return os;
}
ostream &operator<<(ostream &os, map<auto, auto, auto> v) {
    bool flag = false;
    os << '[';
    for (auto [x, y] : v) {
        if (flag) {
            os << ", ";
        }
        flag = true;
        os << x << ": " << y;
    }
    os << ']';
    return os;
}
ostream &operator<<(ostream &os, unordered_set<auto> v) {
    bool flag = false;
    os << '[';
    for (auto x : v) {
        if (flag) {
            os << ' ';
        }
        flag = true;
        os << x;
    }
    os << ']';
    return os;
}
ostream &operator<<(ostream &os, unordered_multiset<auto> v) {
    bool flag = false;
    os << '[';
    for (auto x : v) {
        if (flag) {
            os << ' ';
        }
        flag = true;
        os << x;
    }
    os << ']';
    return os;
}
ostream &operator<<(ostream &os, unordered_map<auto, auto> v) {
    bool flag = false;
    os << '[';
    for (auto [x, y] : v) {
        if (flag) {
            os << ", ";
        }
        flag = true;
        os << x << ": " << y;
    }
    os << ']';
    return os;
}
ostream &operator<<(ostream &os, stack<auto> v) {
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
ostream &operator<<(ostream &os, queue<auto> v) {
    bool flag = false;
    os << '[';
    while (sz(v)) {
        if (flag) {
            os << ' ';
        }
        flag = true;
        os << v.front();
        v.pop();
    }
    os << ']';
    return os;
}
ostream &operator<<(ostream &os, priority_queue<auto> v) {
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
    int st, en, idx, val, x;
    vector<int> A;

    // void init(int st, int en) {
    //     if (st > en) {
    //         return;
    //     }
    //     this->st = st, this->en = en;
    //     A.resize((en - st + 1) * 4 + 5);
    //     fill(all(A), 0);
    //     // fill(all(A), inf);
    //     // fill(all(A), minf);
    // }

    void init(int st, int en, vector<int> &origin) {
        if (st > en) {
            return;
        }
        this->st = st, this->en = en;
        A.resize((en - st + 1) * 4 + 5);
        init(1, st, en, origin);
    }

    void init(int nidx, int st, int en, vector<int> &origin) {
        if (st == en) {
            A[nidx] = origin[st];
            return;
        }
        int mid = (st + en) >> 1;
        init(nidx << 1, st, mid, origin);
        init(nidx << 1 | 1, mid + 1, en, origin);

        A[nidx] = A[nidx << 1] ^ A[nidx << 1 | 1];
        // A[nidx] = min(A[nidx << 1], A[nidx << 1 | 1]);
        // A[nidx] = max(A[nidx << 1], A[nidx << 1 | 1]);
    }

    int solve(int le, int ri, int x) {
        this->x = x;
        return solve(1, st, en, le, ri, __lg(en - st + 1) - 1);
    }

    int solve(int nidx, int st, int en, int le, int ri, int bit) {
        debug(nidx, st, en, le, ri);

        if (st > ri || en < le || le > ri) {
            return 0;
            // return inf;
            // return minf;
        }
        if (le <= st && en <= ri) {
            return A[nidx];
        }
        int mid = (st + en) >> 1;

        if (x & (1 << bit)) {
            if (le >= mid + 1) {
                return solve(nidx << 1, st, mid, le - (mid + 1), ri - (mid + 1), bit - 1);
            }
            else if (en <= mid) {
                return solve(nidx << 1 | 1, mid + 1, en, le + (mid + 1), ri + (mid + 1), bit - 1);
            }
            else {
                return solve(nidx << 1, st, mid, st, ri - (mid + 1), bit - 1) ^ solve(nidx << 1 | 1, mid + 1, en, le + (mid + 1), en, bit - 1);
            }
        }
        else {
            return solve(nidx << 1, st, mid, le, ri, bit - 1) ^ solve(nidx << 1 | 1, mid + 1, en, le, ri, bit - 1);
        }

        // return min(solve(nidx << 1, st, mid), solve(nidx << 1 | 1, mid + 1, en));
        // return max(solve(nidx << 1, st, mid), solve(nidx << 1 | 1, mid + 1, en));
    }

    void update(int idx, int val) {
        this->idx = idx, this->val = val;
        update(1, st, en);
    }

    void update(int nidx, int st, int en) {
        if (st == en) {
            A[nidx] ^= val;

            // A[nidx] += val;
            return;
        }
        int mid = (st + en) >> 1;
        if (idx <= mid) {
            update(nidx << 1, st, mid);
        }
        else {
            update(nidx << 1 | 1, mid + 1, en);
        }
        A[nidx] = A[nidx << 1] ^ A[nidx << 1 | 1];
        // A[nidx] = min(A[nidx << 1], A[nidx << 1 | 1]);
        // A[nidx] = max(A[nidx << 1], A[nidx << 1 | 1]);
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
    vector<int> a(n);
    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }

    n = 1 << (__lg(n) + !!(n & (n - 1)));
    a.resize(n);
    seg.init(0, n - 1, a);

    int lg = __lg(n);

    int Q; cin >> Q;
    while (Q--) {
        int t; cin >> t;
        if (t == 2) {
            int i, x; cin >> i >> x;
            seg.update(i, x);
        }
        else {
            int l, r, x; cin >> l >> r >> x;
            int ret;

            int mid = (n - 1) / 2;

            if (x & (1 << lg)) {
                if (l >= mid + 1) {
                    ret = seg.solve(l - (mid + 1), r - (mid + 1), x);
                }
                else if (r <= mid) {
                    ret = seg.solve(l + (mid + 1), r + (mid + 1), x);
                }
                else {
                    ret = seg.solve(0, r - (mid + 1), x) ^ seg.solve(l + (mid + 1), n - 1, x);
                }
            }
            else {
                ret = seg.solve(l, r, x);
            }


            cout << ret << '\n';
        }
    }
























    return 0;
}