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











const int dx[] = { -1,0,0,1 };
const int dy[] = { 0,-1,1,0 };


int n;
int A[1010][1010];

int dist[6][1010 * 1010];



inline int xy2idx(int x, int y) {
    return x * n + y;
}


int dp[5][1 << 5];

void mkmin(int &x, int y) {
    if (y < x) {
        x = y;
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
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cin >> A[i][j];
        }
    }

    int S = -1;

    vector<int> v;

    vector<vector<pi>> adj(n * n);

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            int cur = xy2idx(i, j);
            for (int d = 0; d < 4; d++) {
                int x = i + dx[d], y = j + dy[d];
                if (x >= 0 && x < n && y >= 0 && y < n) {
                    int nxt = xy2idx(x, y);
                    adj[cur].emplace_back(nxt, A[x][y] > 0 ? A[x][y] : 0);
                }
            }

            if (A[i][j] == -1) {
                S = cur;
            }
            else if (A[i][j] == 0) {
                v.push_back(cur);
            }
        }
    }



    if (sz(v) == 0) {
        cout << 0 << '\n';
        return 0;
    }


    v.push_back(S);


    memset(dist, 0x3f, sizeof(dist));

    auto dijk = [&](int src, int *dist) {
        dist[src] = 0;

        priority_queue<pi, vector<pi>, greater<pi>> pq;

        pq.emplace(0, src);


        while (sz(pq)) {
            auto [d, cur] = pq.top(); pq.pop();

            if (dist[cur] != d) {
                continue;
            }

            for (auto [nxt, w] : adj[cur]) {
                if (dist[nxt] > d + w) {
                    pq.emplace(dist[nxt] = d + w, nxt);
                }
            }
        }
    };

    debug(v);


    for (int i = 0; i < sz(v); i++) {
        dijk(v[i], dist[i]);
    }
    debug(dist[0][12]);

    int sz = sz(v) - 1;


    memset(dp, 0x3f, sizeof(dp));



    for (int bit = 0; bit < 1 << sz; bit++) {
        for (int i = 0; i < sz; i++) {
            if (!(bit >> i & 1)) {
                if (bit == 0) {
                    mkmin(dp[i][bit | 1 << i], dist[sz(v) - 1][v[i]]);
                }
                else {
                    for (int j = 0; j < sz; j++) {
                        if (bit >> j & 1) {
                            mkmin(dp[i][bit | 1 << i], dp[j][bit] + dist[j][v[i]]);
                        }
                    }
                }
            }
        }
    }

    int res = inf;

    for (int i = 0; i < sz; i++) {
        mkmin(res, dp[i][(1 << sz) - 1] + dist[i][S]);
    }


    cout << res << '\n';















    return 0;
}