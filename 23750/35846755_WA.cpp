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
    int node_size, bias;
    vector<pi> A;

    SEG(int st, int en) : node_size(en - st + 1), bias(-st), A(node_size * 2 + 5) {}

    // SEG(int st, int en, auto origin) : node_size(en - st + 1), bias(-st), A(node_size * 2 + 5) {
    //     for (int i = node_size, j = st; j <= en; i++, j++) {
    //         A[i] = origin[j];
    //     }
    //     for (int i = node_size - 1; i; i--) {
    //         A[i] = A[i << 1] + A[i << 1 | 1];
    //         // A[i] = min(A[i << 1], A[i << 1 | 1]);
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
    //         A[i] = A[i << 1] + A[i << 1 | 1];
    //         // A[i] = min(A[i << 1], A[i << 1 | 1]);
    //         // A[i] = max(A[i << 1], A[i << 1 | 1]);
    //     }
    // }

    pi solve(int le, int ri) {
        pi ret = pi(inf, inf);
        // int ret = 0;
        // int ret = inf;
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

    void update(int idx, pi val) {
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








signed main() {
#ifdef LOCAL
    freopen("debug.txt", "w", stderr);
    freopen("output.txt", "w", stdout);
    cerr << fixed << setprecision(20);
#endif
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout << fixed << setprecision(20);






    int n, m; cin >> n >> m;
    vector<pi> A(n);

    vector<pi> zip;
    for (int i = 0; i < n; i++) {
        auto &[l, p] = A[i];
        cin >> l >> p;
    }

    // debug(zip);


    // debug(zip);

    sort(all(A), greater<pi>());

    for (int i = 0; i < n; i++) {
        auto [l, p] = A[i];
        zip.emplace_back(l, i);
    }

    sort(all(zip));

    vector<int> team(m);
    for (auto &i : team) {
        cin >> i;
    }

    sort(all(team));

    SEG tree(0, n - 1);

    for (int i = 0; i < n; i++) {
        auto &[l, p] = A[i];
        l = lower_bound(all(zip), pi(l, i)) - zip.begin();
        // debug(pi(l, i));
        // debug(l);
        tree.update(l, pi(p, -i));
    }

    vector<int> chk(n);

    int res = 0;

    for (int i = 0; i < n; i++) {
        // debug(i);

        if (chk[i]) {
            continue;
        }


        auto [l, p] = A[i];
        debug(i);
        debug(l, p);

        tree.update(l, pi(inf, inf));
        chk[i] = true;

        res += p;

        int cur = team.back() - 1;

        // debug(cur);

        while (cur--) {
            pi mn = tree.solve(0, l);

            mn.second = -mn.second;

            debug(mn);

            int L = A[mn.second].first;

            chk[mn.second] = true;

            tree.update(L, pi(inf, inf));
        }

        team.pop_back();
    }

    cout << res << '\n';

















    return 0;
}