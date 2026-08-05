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




















signed main() {
#ifdef LOCAL
    freopen("debug.txt", "w", stderr);
    freopen("output.txt", "w", stdout);
#endif
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout << fixed << setprecision(20);





    int n; cin >> n;
    map<string, int> ma;

    int all = 0;

    for (int i = 1; i <= n; i++) {
        string s; int t; cin >> s >> t;
        sort(all(s));
        all += t;
        ma[s] += t;
    }

    int a = ma["IN"], b = ma["IU"], c = ma["NU"];
    if (a == 0 && b == 0 && c == 0) {
        cout << max({ ma["II"], ma["NN"], ma["UU"] }) << '\n';
        return 0;
    }

    if (b + c == 0 || a + c == 0 || a + b == 0) {
        int res = -1;
        if (a) {
            res = max(a + ma["II"] + ma["NN"], ma["UU"]);
        }
        else if (b) {
            res = max(b + ma["II"] + ma["UU"], ma["NN"]);
        }
        else {
            res = max(c + ma["NN"] + ma["UU"], ma["II"]);
        }
        cout << res << '\n';
        return 0;
    }




    cout << all << '\n';














    return 0;
}