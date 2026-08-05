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










struct BIT {
    int node_size, bias;
    vector<int> A;

    void init(int st, int en) {
        node_size = en - st + 1;
        bias = 1 - st;
        A.resize(node_size + 5);
        fill(all(A), 0);
    }

    void init(int st, int en, auto origin) {
        node_size = en - st + 1;
        bias = 1 - st;
        A.resize(node_size + 5);

        for (int i = 1, j = st; j <= en; i++, j++) {
            A[i] = origin[j];
        }

        for (int i = 1; i <= node_size; i++) {
            int j = i + (i & -i);
            if (j <= node_size) {
                A[j] += A[i];
            }
        }
    }

    int solve(int idx) {
        idx += bias;
        int ret = 0;
        for (; idx; idx -= idx & -idx) {
            ret += A[idx];
        }
        return ret;
    }

    void update(int idx, int val) {
        idx += bias;
        for (; idx <= node_size; idx += idx & -idx) {
            A[idx] += val;
        }
    }

    int find_kth(int k) {
        int sum = 0, pos = 0;
        for (int i = __lg(node_size); i >= 0; i--) {
            int pos_nxt = pos | (1 << i);
            if (pos_nxt < node_size && sum + A[pos_nxt] < k) {
                pos = pos_nxt;
                sum += A[pos];
            }
        }
        return pos + 1 - bias;
    }
};









signed main() {
#ifdef LOCAL
    freopen("debug.txt", "w", stderr);
    freopen("output.txt", "w", stdout);
#endif
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout << fixed << setprecision(20);






    int n, m; cin >> n >> m;
    vector<int> t(n), s(m);
    vector<int> tzip(n), szip(m);
    for (int i = 0; i < n; i++) {
        cin >> t[i];
        tzip[i] = t[i];
    }
    for (int i = 0; i < m; i++) {
        cin >> s[i];
        szip[i] = s[i];
    }

    sort(all(tzip));
    tzip.erase(unique(all(tzip)), tzip.end());

    for (int i = 0; i < n; i++) {
        t[i] = lower_bound(all(tzip), t[i]) - tzip.begin();
    }

    sort(all(szip));
    szip.erase(unique(all(szip)), szip.end());

    for (int i = 0; i < m; i++) {
        s[i] = lower_bound(all(szip), s[i]) - szip.begin();
    }


    BIT tree;
    tree.init(0, sz(t) - 1);

    vector<pi> v(n);

    for (int i = 0; i < n; i++) {
        tree.update(t[i], 1);
        v[i] = pi(tree.solve(t[i] - 1), tree.solve(sz(t) - 1) - tree.solve(t[i]));
    }

    debug(v);

    auto match = [&](int i, int j, vector<int> &u)->bool {
        return pi(tree.solve(u[i] - 1), tree.solve(sz(u) - 1) - tree.solve(u[i])) == v[j];
    };

    vector<int> fail(sz(t));

    tree.init(0, sz(t) - 1);

    for (int i = 1, j = 0; i < sz(t); i++) {
        while (j && match(i, j, t) == false) {
            for (int l = i - j, tt = j - fail[j - 1]; tt; l++, tt--) {
                tree.update(t[l], -1);
            }
            j = fail[j - 1];
        }

        if (match(i, j, t)) {
            tree.update(t[i], 1);
            fail[i] = ++j;
        }
    }

    tree.init(0, sz(s) - 1);

    vector<int> res;

    for (int i = 0, j = 0; i < sz(s); i++) {
        while (j && match(i, j, s) == false) {
            for (int l = i - j, tt = j - fail[j - 1]; tt; l++, tt--) {
                tree.update(s[l], -1);
            }
            j = fail[j - 1];
        }

        if (match(i, j, s)) {
            if (j == sz(t) - 1) {
                res.push_back(i - j);

                for (int l = i - j, tt = j + 1 - fail[j]; tt; l++, tt--) {
                    tree.update(s[l], -1);
                }

                j = fail[j];
            }
            else {
                ++j;
            }
            tree.update(s[i], 1);
        }

    }






    if (sz(res) == 0) {
        cout << 0 << '\n';
    }
    else {
        for (auto i : res) {
            cout << i + 1 << ' ';
        }
        cout << '\n';
    }















    return 0;
}