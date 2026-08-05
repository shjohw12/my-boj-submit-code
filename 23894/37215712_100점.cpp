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















int F[200200];
vector<int> adj[200200];


int par[200200];
int lv[200200];
int table[20][200200];
bool vis[200200];
bool fin[200200];
bool is_cycle[200200];
bool is1[200200];

vector<int> cycle;
vector<vector<int>> cycles;


void init(int cur, bool flag) {
    vis[cur] = true;
    is1[cur] = flag;
    for (auto nxt : adj[cur]) {
        if (is_cycle[nxt]) {
            continue;
        }
        par[nxt] = cur;
        lv[nxt] = lv[cur] + 1;
        init(nxt, flag);
    }
}


void dfs(int cur) {
    vis[cur] = true;
    for (auto nxt : adj[cur]) {
        if (vis[nxt] == false) {
            par[nxt] = cur;
            dfs(nxt);
        }
        else if (fin[nxt] == false) {
            for (int i = cur;; i = par[i]) {
                cycle.push_back(i);
                debug(i);
                if (i == nxt) {
                    break;
                }
            }
        }
    }
    fin[cur] = true;
}


int kth_anc(int cur, int k) {
    for (int i = 19; i >= 0; i--) {
        if (k & (1 << i)) {
            cur = table[i][cur];
        }
    }
    return cur;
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
    for (int i = 1; i <= n; i++) {
        cin >> F[i];
    }

    for (int i = 2; i <= n; i++) {
        adj[F[i]].push_back(i);
    }


    // 1 포함한 트리 먼저 돌리기
    init(1, true);

    map<int, pi> ma;

    // 사이클 뽑고 트리 만들기
    for (int i = 1; i <= n; i++) {
        if (vis[i] == false) {
            cycle.clear();
            dfs(i);
            for (auto root : cycle) {
                is_cycle[root] = true;
            }
            for (auto root : cycle) {
                par[root] = 0;
                init(root, false);
            }

            cycles.push_back(cycle);
            for (int j = 0; j < sz(cycles.back()); j++) {
                ma[cycles.back()[j]] = pi(sz(cycles) - 1, j);
            }
        }
    }

    for (int i = 1; i <= n; i++) {
        table[0][i] = par[i];
    }

    for (int i = 1; i < 20; i++) {
        for (int j = 1; j <= n; j++) {
            table[i][j] = table[i - 1][table[i - 1][j]];
        }
    }

    int Q; cin >> Q;
    int p = F[1];

    // true 이면 내 컴포넌트, 아니면 다른 컴포넌트

    bool mode = is1[p];


    while (Q--) {
        int t; cin >> t;
        if (t == 1) {
            cin >> p;
            mode = is1[p];
        }
        else if (t == 2) {
            int m, x; cin >> m >> x;
            // 일단 루트까지 올라간다
            if (m > lv[x]) {
                m -= lv[x];
                x = kth_anc(x, lv[x]);


                if (x == 1 && mode) {
                    x = p;
                    --m;

                    m %= lv[x] + 1;
                    x = kth_anc(x, m);
                }
                else {
                    if (x == 1) {
                        x = p;
                        --m;
                    }

                    if (m > lv[x]) {
                        m -= lv[x];
                        x = kth_anc(x, lv[x]);

                        auto it = ma.find(x);
                        assert(it != ma.end());

                        auto [cycleidx, myidx] = it->second;

                        x = cycles[cycleidx][(myidx + m) % sz(cycles[cycleidx])];

                    }
                    else {
                        x = kth_anc(x, m);
                    }
                }
            }
            // m번째 조상이 답
            else {
                x = kth_anc(x, m);
            }

            cout << x << '\n';
        }
        else {
            throw;
        }
    }






















    return 0;
}