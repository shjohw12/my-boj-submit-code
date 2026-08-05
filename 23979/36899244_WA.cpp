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









vector<pi> adj[100100];
int par[20][100100];
pi parw[20][100100];
int lv[100100];
int W[100100];
int in[100100];
int out[100100];
int num = 0;


void dfs(int cur) {
    ++num;
    in[cur] = num;

    for (auto [nxt, w] : adj[cur]) {
        if (nxt == par[0][cur]) {
            continue;
        }
        par[0][nxt] = cur;
        parw[0][nxt] = pi(w, nxt);
        lv[nxt] = lv[cur] + 1;
        W[nxt] = W[cur] + w;
        dfs(nxt);
    }

    ++num;
    out[cur] = num;
}

int getlca(int a, int b) {
    if (lv[a] < lv[b]) {
        swap(a, b);
    }

    int d = lv[a] - lv[b];

    for (int i = 19; i >= 0; i--) {
        if (d & (1 << i)) {
            a = par[i][a];
        }
    }

    if (a == b) {
        return a;
    }


    for (int i = 19; i >= 0; i--) {
        if (par[i][a] != par[i][b]) {
            a = par[i][a], b = par[i][b];
        }
    }

    return par[0][a];
}


pi getmx(int a, int b) {
    if (lv[a] < lv[b]) {
        swap(a, b);
    }

    int d = lv[a] - lv[b];

    pi ret = pi(0, 0);

    for (int i = 19; i >= 0; i--) {
        if (d & (1 << i)) {
            ret = max(ret, parw[i][a]);
            a = par[i][a];
        }
    }


    if (a == b) {
        return ret;
    }


    for (int i = 19; i >= 0; i--) {
        if (par[i][a] != par[i][b]) {
            ret = max(ret, parw[i][a]);
            ret = max(ret, parw[i][b]);
            a = par[i][a], b = par[i][b];
        }
    }

    ret = max(ret, parw[0][a]);
    ret = max(ret, parw[0][b]);


    return ret;
}

int getdist(int a, int b) {
    return W[a] + W[b] - 2 * W[getlca(a, b)];
}







signed main() {
#ifdef LOCAL
    freopen("debug.txt", "w", stderr);
    freopen("output.txt", "w", stdout);
#endif
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout << fixed << setprecision(20);








    int n, Q; cin >> n >> Q;

    for (int i = 1; i < n; i++) {
        int a, b, c; cin >> a >> b >> c;
        adj[a].emplace_back(b, c);
        adj[b].emplace_back(a, c);
    }

    dfs(1);

    for (int i = 1; i < 20; i++) {
        for (int j = 1; j <= n; j++) {
            par[i][j] = par[i - 1][par[i - 1][j]];
            parw[i][j] = max(parw[i - 1][j], parw[i - 1][par[i - 1][j]]);
            // if (i < 3) {
                // debug(i, j, par[i][j], parw[i][j]);
            // }
        }
    }




    while (Q--) {
        int u, v, w, a, b; cin >> u >> v >> w >> a >> b;
        if (lv[u] < lv[v]) {
            swap(u, v);
        }

        if (lv[a] < lv[b]) {
            swap(a, b);
        }

        pi mxw = getmx(u, v);

        debug(u, v, mxw);

        int cut = mxw.second;


        // a - u + (w) + b - v
        if ((in[cut] <= in[a] && in[a] <= out[cut]) && !(in[cut] <= in[b] && in[b] <= out[cut])) {
            cout << getdist(a, u) + getdist(b, v) + w << '\n';
        }
        else if (!(in[cut] <= in[a] && in[a] <= out[cut]) && (in[cut] <= in[b] && in[b] <= out[cut])) {
            cout << getdist(b, u) + getdist(a, v) + w << '\n';
        }
        else {
            cout << getdist(a, b) << '\n';
        }

    }


















    return 0;
}