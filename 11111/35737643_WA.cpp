#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
// using pi = pair<int, int>;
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


const int INF = inf;
using pll = pair<ll, ll>;

struct MinCostFlow
{
    typedef int cap_t;
    typedef long long cost_t;

    bool iszerocap(cap_t cap) { return cap == 0; }

    struct edge
    {
        int target;
        cost_t cost;
        cap_t residual_capacity;
        cap_t orig_capacity;
        int revid;
    };

    vector<vector<edge>> graph;
    int n;
    vector<cost_t> pi;
    bool needNormalize;

    MinCostFlow(int n) : graph(n), n(n), pi(n, 0), needNormalize(false) {}


    bool normalize(int s)
    {
        auto infinite_cost = numeric_limits<cost_t>::max();
        vector<cost_t> dist(n, infinite_cost);
        dist[s] = 0;
        queue<int> q;
        vector<int> v(n), relax_count(n);
        v[s] = 1;
        q.push(s);
        while (!q.empty())
        {
            int cur = q.front();
            v[cur] = 0;
            q.pop();
            if (++relax_count[cur] >= n)
                return false;
            for (const auto &e : graph[cur])
            {
                if (iszerocap(e.residual_capacity))
                    continue;
                auto next = e.target;
                auto ncost = dist[cur] + e.cost;
                if (dist[next] > ncost)
                {
                    dist[next] = ncost;
                    if (v[next])
                        continue;
                    v[next] = 1;
                    q.push(next);
                }
            }
        }
        for (int i = 0; i < n; i++)
            pi[i] = dist[i];
        return true;
    }

    pair<cost_t, cap_t> augmentShortest(int s, int e, cap_t flow_goal)
    {
        auto infinite_cost = numeric_limits<cost_t>::max();
        auto infinite_flow = numeric_limits<cap_t>::max();
        typedef pair<cost_t, int> pq_t;
        priority_queue<pq_t, vector<pq_t>, greater<pq_t>> pq;
        vector<pair<cost_t, cap_t>> dist(n, make_pair(infinite_cost, 0));
        vector<int> from(n, -1), v(n);

        if (needNormalize)
        {
            normalize(s);
            needNormalize = false;
        }

        dist[s] = pair<cost_t, cap_t>(0, infinite_flow);
        pq.emplace(dist[s].first, s);
        while (!pq.empty())
        {
            auto cur = pq.top().second;
            pq.pop();
            if (v[cur])
                continue;
            v[cur] = 1;
            for (const auto &edge : graph[cur])
            {
                auto next = edge.target;
                if (v[next])
                    continue;
                if (iszerocap(edge.residual_capacity))
                    continue;
                auto ncost = dist[cur].first + edge.cost - pi[next] + pi[cur];
                auto nflow = min(dist[cur].second, edge.residual_capacity);
                if (dist[next].first <= ncost)
                    continue;
                dist[next] = make_pair(ncost, nflow);
                from[next] = edge.revid;
                pq.emplace(dist[next].first, next);
            }
        }
        /** augment the shortest path **/
        /* update potential, dist[i].first becomes invalid */
        for (int i = 0; i < n; i++)
        {
            if (iszerocap(dist[i].second))
                continue;
            pi[i] += dist[i].first;
        }
        auto flow = dist[e].second;
        // e is unreachable
        if (iszerocap(flow))
            return make_pair(0, 0);
        // reduced cost of augment path is 0, actual cost is potential difference
        auto pathcost = pi[e] - pi[s];
        // if it costs, we want minimum flow
        if (pathcost >= 0)
            flow = min(flow, flow_goal);
        if (flow <= 0 || iszerocap(flow))
            return make_pair(0, 0);

        for (auto cur = e; from[cur] != -1;)
        {
            auto back_edge = from[cur];
            auto prev = graph[cur][back_edge].target;
            auto forward_edge = graph[cur][back_edge].revid;
            graph[cur][back_edge].residual_capacity += flow;
            graph[prev][forward_edge].residual_capacity -= flow;
            cur = prev;
        }
        return make_pair(pathcost * flow, flow);
    }

    pair<cost_t, cap_t> solve(int s, int e, cap_t flow_goal = numeric_limits<cap_t>::max())
    {
        cost_t total_cost = 0;
        cap_t total_flow = 0;
        for (;;)
        {
            auto res = augmentShortest(s, e, flow_goal - total_flow);
            if (res.second <= 0)
                break;
            total_cost += res.first;
            total_flow += res.second;
        }
        return make_pair(total_cost, total_flow);
    }
    void addedge(int s, int e, cap_t cap, cost_t cost)
    {
        if (s == e)
            return;
        edge forward = { e, cost, cap, cap, (int)graph[e].size() };
        edge backward = { s, -cost, 0, 0, (int)graph[s].size() };
        if (cost < 0)
        {
            needNormalize = true;
        }
        graph[s].emplace_back(forward);
        graph[e].emplace_back(backward);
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

    MinCostFlow mcmf(n * m + 2);
    int S = n * m, T = n * m + 1;

    // debug(mcmf.src, mcmf.sink);

    for (int i = 0; i < n * m; i++) {
        int x = i / m, y = i % m;
        if ((x + y) % 2 == 0) {
            mcmf.addedge(S, i, 1, 0);
            mcmf.addedge(i, T, 1, 0);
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
            mcmf.addedge(i, T, 1, 0);
        }
    }

    debug("HI");

    cout << -mcmf.solve(S, T).first << '\n';





















    return 0;
}