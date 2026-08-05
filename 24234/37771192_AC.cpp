#include<bits/stdc++.h>
#include<ext/pb_ds/assoc_container.hpp>
using namespace __gnu_pbds;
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













using ull = unsigned long long;
const unsigned mod = -1 ^ (1 << 31);

inline unsigned MOD(ull x) {
    x = (x >> 31) + (x & mod);
    return (x >> 31) + (x & mod);
}

using hsh = pair<unsigned, unsigned>;

hsh operator+(hsh l, hsh r) {
    if ((l.first += r.first) > mod) {
        l.first -= mod;
    }

    if ((l.second += r.second) > mod) {
        l.second -= mod;
    }

    return l;
}

void operator+=(hsh &l, hsh r) {
    if ((l.first += r.first) > mod) {
        l.first -= mod;
    }

    if ((l.second += r.second) > mod) {
        l.second -= mod;
    }
}

hsh operator-(hsh l, hsh r) {
    signed t = l.first - r.first;
    if (t <= 0) {
        t += mod;
    }
    l.first = t;

    t = l.second - r.second;
    if (t <= 0) {
        t += mod;
    }
    l.second = t;

    return l;
}

void operator-=(hsh &l, hsh r) {
    signed t = l.first - r.first;
    if (t <= 0) {
        t += mod;
    }
    l.first = t;

    t = l.second - r.second;
    if (t <= 0) {
        t += mod;
    }
    l.second = t;
}

hsh operator*(hsh l, hsh r) {
    l.first = MOD(ull(l.first) * r.first);
    l.second = MOD(ull(l.second) * r.second);

    return l;
}

void operator*=(hsh &l, hsh r) {
    l.first = MOD(ull(l.first) * r.first);
    l.second = MOD(ull(l.second) * r.second);
}

struct myhash {
    size_t operator()(const hsh &p) const {
        return hash<ull>()(ull(p.first) << 32 | p.second);
    };
};

using myset = gp_hash_table<hsh, null_type, myhash>;
using mymap = gp_hash_table<hsh, signed, myhash>;

const hsh I = hsh(10007, 10009);

hsh pw[1001001] = { hsh(1, 1) };



int res[10010];



signed main() {
#ifdef LOCAL
    freopen("debug.txt", "w", stderr);
    freopen("output.txt", "w", stdout);
#endif
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout << fixed << setprecision(20);


    for (int i = 1; i < 1001001; i++) {
        pw[i] = pw[i - 1] * I;
    }

    int n, Q; cin >> n >> Q;
    vector<vector<int>> A(n);
    vector<vector<hsh>> H(n);

    vector<hsh> v, en;

    for (int i = 0; i < n; i++) {
        int l; cin >> l;
        A[i].resize(l);
        H[i].resize(l);
        for (int j = 0; j < l; j++) {
            cin >> A[i][j];

            H[i][j] = pw[j] * hsh(A[i][j], A[i][j]);

            if (j != 0) {
                H[i][j] += H[i][j - 1];
            }

            v.push_back(H[i][j]);

            if (j == l - 1) {
                en.push_back(H[i][j]);
            }
        }
    }


    sort(all(v));
    sort(all(en));

    for (int i = 0; i < n; i++) {
        for (int j = 1; j < sz(A[i]); j++) {
            int val = A[i][j - 1];

            res[val] += (upper_bound(all(v), H[i][j - 1]) - lower_bound(all(v), H[i][j - 1])) -
                (upper_bound(all(en), H[i][j - 1]) - lower_bound(all(en), H[i][j - 1])) -
                (upper_bound(all(v), H[i][j]) - lower_bound(all(v), H[i][j]));
        }
    }


    while (Q--) {
        int q; cin >> q;

        cout << res[q] / 2 << '\n';
    }

























    return 0;
}