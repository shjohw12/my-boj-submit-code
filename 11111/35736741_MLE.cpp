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



struct MCMF {
    struct Edge {
        int nxt, cap, cost, ridx;
    };

    int src, snk;
    vector<int> dist, work;
    vector<uint8_t> vis;
    vector<vector<Edge>> adj;

    MCMF(int n, int src, int snk) : src(src), snk(snk), dist(n + 5), work(n + 5), vis(n + 5), adj(n + 5) {}

    void addedge(int st, int en, int cap, int cost) {
        adj[st].push_back({ en, cap, cost, sz(adj[en]) });
        adj[en].push_back({ st, 0, -cost, sz(adj[st]) - 1 });
    }

    bool spfa() {
        fill(all(dist), inf);
        fill(all(vis), false);

        vector<int> que(1, src);
        dist[src] = 0;

        for (int top = 0; top < sz(que); top++) {
            int cur = que[top];
            vis[cur] = false;
            for (auto &[nxt, cap, cost, _] : adj[cur]) {
                if (cap > 0 && dist[nxt] > dist[cur] + cost) {
                    dist[nxt] = dist[cur] + cost;
                    if (vis[nxt] == false) {
                        que.push_back(nxt);
                        vis[nxt] = true;
                    }
                }
            }
        }

        return dist[snk] != inf;
    }

    int dfs(int cur, int flow) {
        if (cur == snk) {
            return flow;
        }

        vis[cur] = true;

        for (int &i = work[cur]; i < sz(adj[cur]); i++) {
            auto &[nxt, cap, cost, ridx] = adj[cur][i];
            if (vis[nxt] || cap == 0 || dist[nxt] != dist[cur] + cost) {
                continue;
            }
            int &rcap = adj[nxt][ridx].cap;
            int ret = dfs(nxt, min(flow, cap));
            if (ret) {
                cap -= ret;
                rcap += ret;
                return ret;
            }
        }

        return 0;
    }

    pi solve() {
        pi ret = pi(0, 0);
        while (spfa()) {
            fill(all(work), 0);
            for (int flow = dfs(src, inf); flow; flow = dfs(src, inf)) {
                ret.first += flow;
                ret.second += flow * dist[snk];
            }
        }
        return ret;
    }
};




const int score[][5] = { {10,8,7,5,1} , {8,6,4,3,1} , {7,4,3,2,1} , {5,3,2,2,1} , {1,1,1,1,0} };

inline int getscore(char a, char b) {
    if (a == 'F') {
        a = 'E';
    }
    if (b == 'F') {
        b = 'E';
    }
    return score[a - 'A'][b - 'A'];
}



char A[55][55];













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
    for (int i = 0; i < n; i++) {
        cin >> A[i];
    }

    MCMF mcmf(n * m + 5, n * m + 1, n * m + 2);

    for (int i = 0; i < n * m; i++) {
        int x = i / m, y = i % m;
        if ((x + y) % 2 == 0) {
            mcmf.addedge(mcmf.src, i, 1, 0);
            mcmf.addedge(i, mcmf.snk, 1, 0);
            if (x != 0) {
                mcmf.addedge(i, i - n, 1, -getscore(A[x][y], A[x - 1][y]));
            }
            if (y != 0) {
                mcmf.addedge(i, i - 1, 1, -getscore(A[x][y], A[x][y - 1]));
            }
            if (x != n - 1) {
                mcmf.addedge(i, i + n, 1, -getscore(A[x][y], A[x + 1][y]));
            }
            if (y != m - 1) {
                mcmf.addedge(i, i + 1, 1, -getscore(A[x][y], A[x][y + 1]));
            }
        }
        else {
            mcmf.addedge(i, mcmf.snk, 1, 0);
        }
    }

    cout << -mcmf.solve().second << '\n';





















    return 0;
}