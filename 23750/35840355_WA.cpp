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

    multiset<pi, greater<pi>> A;
    multiset<pi> B;

    for (int i = 1; i <= n; i++) {
        int l, p; cin >> l >> p;
        A.insert(pi(l, p));
        B.insert(pi(p, -l));
    }

    vector<int> team(m);
    for (auto &i : team) {
        cin >> i;
    }

    sort(all(team), greater<int>());


    int res = 0;

    // x명
    for (auto x : team) {
        auto it = A.begin();
        auto [l, p] = *it;
        res += p;
        A.erase(A.begin());
        B.erase(B.find(pi(p, -l)));

        for (int i = 0; i < x - 1; i++) {
            it = B.begin();
            p = it->first, l = -(it->second);
            B.erase(it);
            A.erase(A.find(pi(l, p)));
        }
    }

    cout << res << '\n';





















    return 0;
}