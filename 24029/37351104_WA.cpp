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












int n;


vector<int> adj[200200];
int res[200200];

int root = -1;
int D = 0;

void getd(int cur, int d = 0, int p = -1) {
    if (d > D) {
        D = d;
        root = cur;
    }
    for (auto nxt : adj[cur]) {
        if (nxt != p) {
            getd(nxt, d + 1, cur);
        }
    }
}

int dep[200200];

void getdep(int cur, int p = -1) {
    for (auto nxt : adj[cur]) {
        if (nxt != p) {
            getdep(nxt, cur);
            dep[cur] = max(dep[cur], dep[nxt] + 1);
        }
    }
}


void solve(int cur, int p = -1) {
    vector<int> v;

    if (p != -1) {
        v.push_back(dep[cur]);
    }
    else {
        dep[cur] = 0;
    }

    for (auto nxt : adj[cur]) {
        if (nxt != p) {
            v.push_back(dep[nxt] + 1);
        }
    }



    sort(all(v), greater<int>());

    debug(cur, v);

    if (sz(v) >= 3) {
        v[0] = v[2];
        v[1] = v[2];

        vector<int> imos(v[0] + 1);

        for (int i = 0; i < sz(v); i++) {
            int val = v[i];
            // 1 부터 val 에 1 더함
            ++imos[1];

            if (val != v[0]) {
                --imos[val + 1];
            }
        }

        for (int i = 1; i <= v[0] && 2 * i <= n; i++) {
            res[2 * i] = max(res[2 * i], imos[i]);
        }
    }



    vector<int> pf(sz(adj[cur])), sf(sz(adj[cur]));

    for (int i = 0; i < sz(adj[cur]); i++) {
        int nxt = adj[cur][i];

        int d = nxt != p ? dep[nxt] + 2 : 0;

        pf[i] = sf[i] = d;
    }

    for (int i = 1; i < sz(adj[cur]); i++) {
        pf[i] = max(pf[i - 1], pf[i]);
    }

    for (int i = sz(adj[cur]) - 2; i >= 0; i--) {
        sf[i] = max(sf[i], sf[i + 1]);
    }

    for (int i = 0; i < sz(adj[cur]); i++) {
        int nxt = adj[cur][i];

        if (nxt != p) {
            int P = i == 0 ? 0 : pf[i - 1];
            int S = i == sz(adj[cur]) - 1 ? 0 : sf[i + 1];

            dep[nxt] = max({ P,S,dep[cur] + 1 });
        }
    }

    for (auto nxt : adj[cur]) {
        if (nxt != p) {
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






    cin >> n;
    for (int i = 1; i < n; i++) {
        int a, b; cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    getd(1);
    assert(~root);
    D = 0;
    getd(root);


    for (int i = 1; i <= n; i++) {
        if (i <= D) {
            res[i] = 2;
        }
        else {
            res[i] = 1;
        }
    }

    getdep(1);
    solve(1);




    for (int i = 1; i <= n; i++) {
        if (i <= D) {
            assert(res[i] >= 2);
        }
        else {
            assert(res[i] == 1);
        }
        cout << res[i] << '\n';
    }













    return 0;
}