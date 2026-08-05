#include<bits/stdc++.h>
// #define int ll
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











int n;
vector<int> adj[5050];
int farup[5050];
int fardown[5050];
int cnt[5050];
ll res = 0;


void getdown(int cur, int p = -1) {
    for (auto nxt : adj[cur]) {
        if (nxt != p) {
            getdown(nxt, cur);
            fardown[cur] = max(fardown[cur], fardown[nxt] + 1);
        }
    }
}

void solve(int cur, int p = -1) {
    debug(cur, farup[cur]);

    int mx = minf;

    for (int i = 0; i < sz(adj[cur]); i++) {
        int nxt = adj[cur][i];
        if (nxt != p) {
            farup[nxt] = max(farup[nxt], mx + 2);
            mx = max(mx, fardown[nxt]);
        }
    }

    mx = minf;

    for (int i = sz(adj[cur]) - 1; i >= 0; i--) {
        int nxt = adj[cur][i];
        if (nxt != p) {
            farup[nxt] = max(farup[nxt], mx + 2);
            mx = max(mx, fardown[nxt]);
        }
    }

    pi smx = pi(minf, minf);
    vector<int> v;
    if (p != -1) {
        smx.first = farup[cur];
        v.push_back(farup[cur]);
    }

    for (auto nxt : adj[cur]) {
        if (nxt != p) {
            int f = fardown[nxt] + 1;
            v.push_back(f);
            if (f > smx.first) {
                smx = pi(f, smx.first);
            }
            else if (f == smx.first) {
                smx = pi(f, f);
            }
            else if (f > smx.second) {
                smx.second = f;
            }
        }
    }


    mx = minf;
    if (p != -1) {
        int f = farup[cur];
        if (f == smx.first) {
            smx.first = minf;
        }
        else if (f == smx.second) {
            smx.second = minf;
        }
        else {
            mx = max(mx, f);
        }
    }

    for (auto nxt : adj[cur]) {
        if (nxt != p) {
            int f = fardown[nxt] + 1;
            if (f == smx.first) {
                smx.first = minf;
            }
            else if (f == smx.second) {
                smx.second = minf;
            }
            else {
                mx = max(mx, f);
            }
        }
    }

    if (mx >= 1) {
        vector<int> imos(mx + 1);

        if (p != -1) {
            int f = farup[cur];
            ++imos[1];
            if (f + 1 < sz(imos)) {
                --imos[f + 1];
            }
        }

        for (auto nxt : adj[cur]) {
            if (nxt != p) {
                int f = fardown[nxt] + 1;
                ++imos[1];
                if (f + 1 < sz(imos)) {
                    --imos[f + 1];
                }
            }
        }

        for (int i = 1; i < sz(imos); i++) {
            imos[i] += imos[i - 1];
            if (imos[i] < 3) {
                break;
            }
            res += ll(imos[i]) * ll(imos[i] - 1) * ll(imos[i] - 2) / 6;
        }
    }



    for (auto nxt : adj[cur]) {
        if (nxt != p) {
            farup[nxt] = max(farup[nxt], farup[cur] + 1);
            solve(nxt, cur);
        }
    }
}



signed main() {
#ifdef LOCAL
    freopen("debug.txt", "w", stderr);
    freopen("output.txt", "w", stdout);
#endif
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout << fixed << setprecision(20);




    int n; cin >> n;
    if (n == 1) {
        cout << 0 << '\n';
        return 0;
    }
    for (int i = 1; i < n; i++) {
        int a, b; cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }


    getdown(1);
    solve(1);

    cout << res << '\n';
























    return 0;
}