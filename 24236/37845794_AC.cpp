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



const array<int, 9> INF = { inf,inf,inf,inf,inf,inf,inf,inf,inf };


int R, C;


struct SEG {
    int st, en, le, ri, idx, val, k;
    vector<array<int, 9>> A;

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

    void init(int st, int en, auto origin) {
        if (st > en) {
            return;
        }
        this->st = st, this->en = en;
        A.resize((en - st + 1) * 4 + 5);
        init(1, st, en, origin);
    }

    void init(int nidx, int st, int en, auto origin) {
        A[nidx] = INF;
        if (st == en) {
            if (origin[st] < 0) {
                A[nidx][0 * 3 + 0] = 0;
                A[nidx][1 * 3 + 1] = -origin[st] * C;
                A[nidx][2 * 3 + 2] = min(C * (-origin[st] + 1), R);

            }
            else if (origin[st] == 0) {
                A[nidx][0 * 3 + 0] = C;
                A[nidx][1 * 3 + 1] = 0;
                A[nidx][2 * 3 + 2] = C;
            }
            else {
                A[nidx][0 * 3 + 0] = min(C * (origin[st] + 1), R);
                A[nidx][1 * 3 + 1] = origin[st] * C;
                A[nidx][2 * 3 + 2] = 0;
            }

            return;
        }
        int mid = (st + en) >> 1;
        init(nidx << 1, st, mid, origin);
        init(nidx << 1 | 1, mid + 1, en, origin);

        for (int i = 0; i < 9; i++) {
            if (A[nidx << 1][i] == inf) {
                continue;
            }
            int L1 = i / 3;
            int L2 = i % 3;
            for (int j = 0; j < 9; j++) {
                if (A[nidx << 1 | 1][j] == inf) {
                    continue;
                }
                int R1 = j / 3;
                int R2 = j % 3;
                if (L2 != R1) {
                    A[nidx][L1 * 3 + R2] = min(A[nidx][L1 * 3 + R2], A[nidx << 1][i] + A[nidx << 1 | 1][j]);
                }
            }
        }

    }

    array<int, 9> solve(int le, int ri) {
        this->le = le, this->ri = ri;
        return solve(1, st, en);
    }

    array<int, 9> solve(int nidx, int st, int en) {
        if (st > ri || en < le || le > ri) {
            return INF;
            // return inf;
            // return minf;
        }
        if (le <= st && en <= ri) {
            return A[nidx];
        }
        int mid = (st + en) >> 1;

        array<int, 9> ret = INF;

        array<int, 9> lret = solve(nidx << 1, st, mid);
        array<int, 9> rret = solve(idx << 1 | 1, mid + 1, en);

        for (int i = 0; i < 9; i++) {
            if (lret[i] == inf) {
                continue;
            }
            int L1 = i / 3;
            int L2 = i % 3;
            for (int j = 0; j < 9; j++) {
                if (rret[j] == inf) {
                    continue;
                }
                int R1 = j / 3;
                int R2 = j % 3;
                if (L2 != R1) {
                    ret[L1 * 3 + R2] = min(ret[L1 * 3 + R2], lret[i] + rret[j]);
                }
            }
        }

        return ret;
        // return  +solve(nidx << 1 | 1, mid + 1, en);
        // return min(solve(nidx << 1, st, mid), solve(nidx << 1 | 1, mid + 1, en));
        // return max(solve(nidx << 1, st, mid), solve(nidx << 1 | 1, mid + 1, en));
    }

    void update(int idx, int val) {
        this->idx = idx, this->val = val;
        update(1, st, en);
    }

    void update(int nidx, int st, int en) {
        if (st == en) {
            if (val < 0) {
                A[nidx][0 * 3 + 0] = 0;
                A[nidx][1 * 3 + 1] = -val * C;
                A[nidx][2 * 3 + 2] = min(C * (-val + 1), R);

            }
            else if (val == 0) {
                A[nidx][0 * 3 + 0] = C;
                A[nidx][1 * 3 + 1] = 0;
                A[nidx][2 * 3 + 2] = C;
            }
            else {
                A[nidx][0 * 3 + 0] = min(C * (val + 1), R);
                A[nidx][1 * 3 + 1] = val * C;
                A[nidx][2 * 3 + 2] = 0;
            }

            return;
        }
        int mid = (st + en) >> 1;
        if (idx <= mid) {
            update(nidx << 1, st, mid);
        }
        else {
            update(nidx << 1 | 1, mid + 1, en);
        }

        A[nidx] = INF;

        for (int i = 0; i < 9; i++) {
            if (A[nidx << 1][i] == inf) {
                continue;
            }
            int L1 = i / 3;
            int L2 = i % 3;
            for (int j = 0; j < 9; j++) {
                if (A[nidx << 1 | 1][j] == inf) {
                    continue;
                }
                int R1 = j / 3;
                int R2 = j % 3;
                if (L2 != R1) {
                    A[nidx][L1 * 3 + R2] = min(A[nidx][L1 * 3 + R2], A[nidx << 1][i] + A[nidx << 1 | 1][j]);
                }
            }
        }

        // A[nidx] = A[nidx << 1] + A[nidx << 1 | 1];
        // A[nidx] = min(A[nidx << 1], A[nidx << 1 | 1]);
        // A[nidx] = max(A[nidx << 1], A[nidx << 1 | 1]);
    }
} seg;



int A[100100];




signed main() {
#ifdef LOCAL
    freopen("debug.txt", "w", stderr);
    freopen("output.txt", "w", stdout);
#endif
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout << fixed << setprecision(20);





    int n, T; cin >> n >> R >> C >> T;
    for (int i = 1; i <= n; i++) {
        cin >> A[i];
    }

    seg.init(1, n, A);



    while (1) {
        array<int, 9> ret = seg.solve(1, n);
        int res = inf;
        for (int i = 0; i < 9; i++) {
            res = min(res, ret[i]);
        }

        cout << res << '\n';

        if (T == 0) {
            break;
        }

        --T;

        int k, v; cin >> k >> v;
        seg.update(k, v);
    }

























    return 0;
}