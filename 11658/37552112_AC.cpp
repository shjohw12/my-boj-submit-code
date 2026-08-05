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




struct SEG2D {
    int x_size, y_size, x_bias, y_bias;
    vector<vector<int>> A;

    void init(int x1, int x2, int y1, int y2) {
        if (x1 <= x2 && y1 <= y2) {
            x_size = x2 - x1 + 1, x_bias = -x1;
            y_size = y2 - y1 + 1, y_bias = -y1;
            A.resize(x_size * 2 + 5);
            for (auto &v : A) {
                v.resize(y_size * 2 + 5);
                fill(all(v), 0);
                // fill(all(v), inf);
                // fill(all(v), minf);
            }
        }
    }

    int ysolve(int x, int y1, int y2) {
        int ret = 0;
        // int ret = inf;
        // int ret = minf;

        for (y1 += y_size + y_bias, y2 += y_size + y_bias; y1 <= y2; y1 >>= 1, y2 >>= 1) {
            if (y1 & 1) {
                ret += A[x][y1];
                // ret = min(ret, A[x][y1]);
                // ret = max(ret, A[x][y1]);
                ++y1;
            }
            if (~y2 & 1) {
                ret += A[x][y2];
                // ret = min(ret, A[x][y2]);
                // ret = max(ret, A[x][y2]);
                --y2;
            }
        }

        return ret;
    }

    int solve(int x1, int x2, int y1, int y2) {
        int ret = 0;
        // int ret = inf;
        // int ret = minf;

        for (x1 += x_size + x_bias, x2 += x_size + x_bias; x1 <= x2; x1 >>= 1, x2 >>= 1) {
            if (x1 & 1) {
                ret += ysolve(x1, y1, y2);
                // ret = min(ret, ysolve(x1, y1, y2));
                // ret = max(ret, ysolve(x1, y1, y2));
                ++x1;
            }
            if (~x2 & 1) {
                ret += ysolve(x2, y1, y2);
                // ret = min(ret, ysolve(x2, y1, y2));
                // ret = max(ret, ysolve(x2, y1, y2));
                --x2;
            }
        }

        return ret;
    }

    void update(int x, int y, int val) {
        x += x_size + x_bias;
        y += y_size + y_bias;
        A[x][y] = val;

        for (int i = y >> 1; i; i >>= 1) {
            A[x][i] = A[x][i << 1] + A[x][i << 1 | 1];
            // A[x][i] = min(A[x][i << 1], A[x][i << 1 | 1]);
            // A[x][i] = max(A[x][i << 1], A[x][i << 1 | 1]);
        }

        for (x >>= 1; x; x >>= 1) {
            for (int i = y; i; i >>= 1) {
                A[x][i] = A[x << 1][i] + A[x << 1 | 1][i];
                // A[x][i] = min(A[x][i << 1], A[x][i << 1 | 1]);
                // A[x][i] = max(A[x][i << 1], A[x][i << 1 | 1]);
            }
        }
    }
} seg;












signed main() {
#ifdef LOCAL
    freopen("debug.txt", "w", stderr);
    freopen("output.txt", "w", stdout);
#endif
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout << fixed << setprecision(20);




    int n, Q; cin >> n >> Q;
    seg.init(1, n, 1, n);
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            int a; cin >> a;
            seg.update(i, j, a);
        }
    }


    while (Q--) {
        int t; cin >> t;
        if (t == 0) {
            int x, y, c; cin >> x >> y >> c;
            seg.update(x, y, c);
        }
        else {
            int x1, y1, x2, y2; cin >> x1 >> y1 >> x2 >> y2;
            cout << seg.solve(x1, x2, y1, y2) << '\n';
        }
    }























    return 0;
}