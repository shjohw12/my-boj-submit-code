// #pragma GCC optimize("Ofast")
// #pragma GCC target("sse,sse2,sse3,ssse3,sse4,avx,avx2")
#include<bits/stdc++.h>
// #include<ext/pb_ds/assoc_container.hpp>
// #include<ext/pb_ds/tree_policy.hpp>
// #include<ext/rope>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

#ifdef LOCAL
ostream &operator<<(ostream &os, pair<auto, auto> p) {
    return os << '(' << p.first << ' ' << p.second << ')';
}
ostream &operator<<(ostream &os, tuple<auto, auto, auto> t) {
    return os << '(' << get<0>(t) << ' ' << get<1>(t) << ' ' << get<2>(t) << ')';
}
ostream &operator<<(ostream &os, tuple<auto, auto, auto, auto> t) {
    return os << '(' << get<0>(t) << ' ' << get<1>(t) << ' ' << get<2>(t) << ' ' << get<3>(t) << ')';
}
ostream &operator<<(ostream &os, tuple<auto, auto, auto, auto, auto> t) {
    return os << '(' << get<0>(t) << ' ' << get<1>(t) << ' ' << get<2>(t) << ' ' << get<3>(t) << ' ' << get<4>(t) << ')';
}
template<typename C, typename T = typename enable_if<!is_same<C, string>::value, typename C::value_type>::type>
ostream &operator<<(ostream &os, C container) {
    os << '[';
    bool flag = false;
    for (auto x : container) {
        if (flag) {
            os << ' ';
        }
        flag = true;
        os << x;
    }
    return os << ']';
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
char A[1010][1010];



inline int xy2idx(int x, int y) {
    return x * n + y;
}

int par[1010 * 1010];
int zmrl[1010 * 1010];
vector<pi> adj[1010 * 1010];

int Find(int x) {
    if (par[x] == -1) {
        return x;
    }
    par[x] = Find(par[x]);
    return par[x];
}


void Union(int x, int y) {
    x = Find(x), y = Find(y);
    if (x != y) {
        par[x] = y;
        zmrl[y] += zmrl[x];
    }
}

const int ddx[] = { -1,0,0,1 };
const int ddy[] = { 0,-1,1,0 };

const int dx[] = { -1,-1,-1,0,0,1,1,1 };
const int dy[] = { -1,0,1,-1,1,-1,0,1 };



signed main() {
#ifdef LOCAL
    freopen("debug.txt", "w", stderr);
    freopen("output.txt", "w", stdout);
#endif
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout << fixed << setprecision(20);



    memset(par, -1, sizeof(par));
    fill(&zmrl[0], &zmrl[0] + 1010 * 1010, 1);


    cin >> n;
    for (int i = 0; i < n; i++) {
        cin >> A[i];
    }



    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            int cur = xy2idx(i, j);
            if (cur == 0 || cur == n * n - 1) {
                continue;
            }

            for (int d = 0; d < 4; d++) {
                int nx = i + ddx[d], ny = j + ddy[d];
                if (nx >= 0 && nx < n && ny >= 0 && ny < n && A[i][j] == A[nx][ny]) {
                    Union(cur, xy2idx(nx, ny));
                }
            }
        }
    }


    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            int cur = xy2idx(i, j);
            if (cur == 0 || cur == n * n - 1) {
                continue;
            }
            cur = Find(cur);

            for (int d = 0; d < 8; d++) {
                int nx = i + dx[d], ny = j + dy[d];
                if (nx >= 0 && nx < n && ny >= 0 && ny < n) {
                    int nxt = xy2idx(nx, ny);
                    if (nxt != 0 && nxt != n * n - 1) {
                        nxt = Find(nxt);
                        if (cur != nxt) {
                            adj[cur].emplace_back(nxt, zmrl[nxt]);
                            adj[nxt].emplace_back(cur, zmrl[cur]);
                        }
                    }
                }
            }
        }
    }

    debug(Find(5));
    debug(Find(14));
    debug(Find(20));

    debug(zmrl[Find(5)]);
    debug(zmrl[Find(14)]);
    debug(zmrl[Find(20)]);

    // debug(Find(1));
    // debug(zmrl[Find(1)]);

    int top = n * n;
    int bot = n * n + 1;
    int left = n * n + 2;
    int right = n * n + 3;

    for (int i = 0; i < n; i++) {
        int idx = xy2idx(0, i);
        if (idx != 0 && idx != n * n - 1) {
            idx = Find(idx);
            adj[top].emplace_back(idx, zmrl[idx]);
            adj[idx].emplace_back(top, 0);

        }

        idx = xy2idx(n - 1, i);
        if (idx != 0 && idx != n * n - 1) {
            idx = Find(idx);

            adj[bot].emplace_back(idx, zmrl[idx]);
            adj[idx].emplace_back(bot, 0);
        }


        idx = xy2idx(i, 0);
        if (idx != 0 && idx != n * n - 1) {
            idx = Find(idx);

            adj[left].emplace_back(idx, zmrl[idx]);
            adj[idx].emplace_back(left, 0);
        }


        idx = xy2idx(i, n - 1);
        if (idx != 0 && idx != n * n - 1) {
            idx = Find(idx);

            adj[right].emplace_back(idx, zmrl[idx]);
            adj[idx].emplace_back(right, 0);
        }
    }


    int res = inf;

    debug(adj[36]);

    auto dijk = [&](int S, int t1, int t2)->int {
        vector<int> dist(n * n + 10, inf);
        dist[S] = 0;

        priority_queue<pi, vector<pi>, greater<pi>> pq;

        pq.emplace(0, S);

        while (sz(pq)) {
            auto [d, cur] = pq.top(); pq.pop();
            if (dist[cur] != d) {
                continue;
            }
            debug(d, cur);

            for (auto [nxt, w] : adj[cur]) {
                if (dist[nxt] > d + w) {
                    dist[nxt] = d + w;
                    pq.emplace(d + w, nxt);
                }
            }
        }

        debug(S, t1, dist[t1]);
        debug(S, t2, dist[t2]);

        return min(dist[t1], dist[t2]);
    };


    res = min(res, dijk(top, left, bot));
    res = min(res, dijk(bot, top, right));
    res = min(res, dijk(left, right, top));
    res = min(res, dijk(right, left, bot));

    cout << res << '\n';
















    return 0;
}