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






struct MNSEG {
    int node_size, bias;
    vector<int> A;

    MNSEG(int st, int en) : node_size(en - st + 1), bias(-st), A(node_size * 2 + 5, inf) {}

    // SEG(int st, int en, auto origin) : node_size(en - st + 1), bias(-st), A(node_size * 2 + 5) {
    //     for (int i = node_size, j = st; j <= en; i++, j++) {
    //         A[i] = origin[j];
    //     }
    //     for (int i = node_size - 1; i; i--) {
    //         // A[i] = A[i << 1] + A[i << 1 | 1];
    //         A[i] = min(A[i << 1], A[i << 1 | 1]);
    //         // A[i] = max(A[i << 1], A[i << 1 | 1]);
    //     }
    // }

    // void init(int st, int en) {
    //     node_size = en - st + 1;
    //     bias = -st;
    //     A.resize(node_size * 2 + 5);
    // }

    // void init(int st, int en, auto origin) {
    //     node_size = en - st + 1;
    //     bias = -st;
    //     A.resize(node_size * 2 + 5);

    //     for (int i = node_size, j = st; j <= en; i++, j++) {
    //         A[i] = origin[j];
    //     }
    //     for (int i = node_size - 1; i; i--) {
    //         // A[i] = A[i << 1] + A[i << 1 | 1];
    //         A[i] = min(A[i << 1], A[i << 1 | 1]);
    //         // A[i] = max(A[i << 1], A[i << 1 | 1]);
    //     }
    // }

    int solve(int le, int ri) {
        // int ret = 0;
        int ret = inf;
        // int ret = minf;
        for (le += node_size + bias, ri += node_size + bias; le <= ri; le >>= 1, ri >>= 1) {
            if (le & 1) {
                // ret += A[le];
                ret = min(ret, A[le]);
                // ret = max(ret, A[le]);
                ++le;
            }
            if (~ri & 1) {
                // ret += A[ri];
                ret = min(ret, A[ri]);
                // ret = max(ret, A[ri]);
                --ri;
            }
        }
        return ret;
    }

    void update(int idx, int val) {
        idx += node_size + bias;

        A[idx] = val;
        // A[idx] += val;

        for (idx >>= 1; idx; idx >>= 1) {
            // A[idx] = A[idx << 1] + A[idx << 1 | 1];
            A[idx] = min(A[idx << 1], A[idx << 1 | 1]);
            // A[idx] = max(A[idx << 1], A[idx << 1 | 1]);
        }
    }
};



struct MXSEG {
    int node_size, bias;
    vector<int> A;

    MXSEG(int st, int en) : node_size(en - st + 1), bias(-st), A(node_size * 2 + 5, minf) {}

    // SEG(int st, int en, auto origin) : node_size(en - st + 1), bias(-st), A(node_size * 2 + 5) {
    //     for (int i = node_size, j = st; j <= en; i++, j++) {
    //         A[i] = origin[j];
    //     }
    //     for (int i = node_size - 1; i; i--) {
    //         // A[i] = A[i << 1] + A[i << 1 | 1];
    //         A[i] = min(A[i << 1], A[i << 1 | 1]);
    //         // A[i] = max(A[i << 1], A[i << 1 | 1]);
    //     }
    // }

    // void init(int st, int en) {
    //     node_size = en - st + 1;
    //     bias = -st;
    //     A.resize(node_size * 2 + 5);
    // }

    // void init(int st, int en, auto origin) {
    //     node_size = en - st + 1;
    //     bias = -st;
    //     A.resize(node_size * 2 + 5);

    //     for (int i = node_size, j = st; j <= en; i++, j++) {
    //         A[i] = origin[j];
    //     }
    //     for (int i = node_size - 1; i; i--) {
    //         // A[i] = A[i << 1] + A[i << 1 | 1];
    //         // A[i] = min(A[i << 1], A[i << 1 | 1]);
    //         A[i] = max(A[i << 1], A[i << 1 | 1]);
    //     }
    // }

    int solve(int le, int ri) {
        // int ret = 0;
        // int ret = inf;
        int ret = minf;
        for (le += node_size + bias, ri += node_size + bias; le <= ri; le >>= 1, ri >>= 1) {
            if (le & 1) {
                // ret += A[le];
                // ret = min(ret, A[le]);
                ret = max(ret, A[le]);
                ++le;
            }
            if (~ri & 1) {
                // ret += A[ri];
                // ret = min(ret, A[ri]);
                ret = max(ret, A[ri]);
                --ri;
            }
        }
        return ret;
    }

    void update(int idx, int val) {
        idx += node_size + bias;

        A[idx] = val;
        // A[idx] += val;

        for (idx >>= 1; idx; idx >>= 1) {
            // A[idx] = A[idx << 1] + A[idx << 1 | 1];
            // A[idx] = min(A[idx << 1], A[idx << 1 | 1]);
            A[idx] = max(A[idx << 1], A[idx << 1 | 1]);
        }
    }
};





int A[200200];
int L[200200];
int R[200200];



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
    for (int i = 0; i < n; i++) {
        cin >> A[i] >> L[i] >> R[i];
    }


    int res = -1;

    priority_queue<pi, vector<pi>, greater<pi>> wait, now;

    MNSEG mntree(0, n - 1);
    MXSEG mxtree(0, n - 1);

    for (int i = 0; i < n; i++) {
        auto [a, l, r] = tuple(A[i], L[i], R[i]);

        while (sz(wait) && wait.top().first == i) {
            auto [_, idx] = wait.top(); wait.pop();
            now.emplace(idx + R[idx], idx);
            mntree.update(idx, A[idx]);
            mxtree.update(idx, A[idx]);
        }

        if (i - L[i] >= 0) {
            int le = max(0LL, i - R[i]);
            int ri = i - L[i];

            int ret = mntree.solve(le, ri);

            res = max(res, a - ret);

            ret = mxtree.solve(le, ri);

            res = max(res, ret - a);
        }



        while (sz(now) && now.top().first == i) {
            auto [_, idx] = now.top(); now.pop();
            mntree.update(idx, inf);
            mxtree.update(idx, minf);
        }


        wait.emplace(i + l, i);
    }


    cout << res << '\n';










    return 0;
}