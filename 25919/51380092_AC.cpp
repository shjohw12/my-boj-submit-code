#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
#ifdef LOCAL
template<typename T1, typename T2>
ostream& operator<<(ostream& os, pair<T1, T2> p) {
    return os << '(' << p.first << ' ' << p.second << ')';
}
template<typename T, size_t N> struct tuplePrinter {
    static ostream& print(ostream& os, T t) { return tuplePrinter<T, N - 1>::print(os, t) << ' ' << get<N - 1>(t); }
};
template<typename T> struct tuplePrinter<T, 1> {
    static ostream& print(ostream& os, T t) { return os << get<0>(t); }
};
template<typename ...args> ostream& print_tuple(ostream& os, tuple<args...> t) {
    return tuplePrinter<decltype(t), sizeof...(args)>::print(os << '(', t) << ')';
}
template<typename ...args> ostream& operator<<(ostream& os, const tuple<args...> t) {
    return print_tuple(os, t);
}
template<typename T1, typename T2, typename T3>
ostream& operator<<(ostream& os, priority_queue<T1, T2, T3> v) {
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
template<typename C, typename T = typename enable_if<!is_same<C, string>::value, typename C::value_type>::type>
ostream& operator<<(ostream& os, C container) {
    bool flag = false;
    os << '[';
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
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;





















signed main() {
#ifdef LOCAL
    freopen("debug.txt", "w", stderr);
    freopen("output.txt", "w", stdout);
#endif
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout << fixed << setprecision(20);








    int n, m; cin >> n >> m;
    vector<vector<int>> grid(n);

    int curLevel, curEx, goalLevel; cin >> curLevel >> curEx >> goalLevel;

    int x = 0, y = 0;

    for (int i = 0; i < n; i++) {
        grid[i].resize(m);
        for (int j = 0; j < m; j++) {
            cin >> grid[i][j];
            if (grid[i][j] == -3) {
                x = i, y = j;
            }
        }
    }

    const int dx[] = { -1,0,0,1 };
    const int dy[] = { 0,-1,1,0 };

    using Node = tuple<int, int, int>;

    priority_queue<Node, vector<Node>, greater<Node>> pq;

    vector<vector<char>> vis(n);
    for (auto& x : vis) {
        x.resize(m);
    }


    vis[x][y] = true;

    auto valid = [&](int x, int y)->bool {
        return x >= 0 && x < n&& y >= 0 && y < m&& grid[x][y] != -1 && vis[x][y] == false;
    };

    bool dest = false;

    while (1) {
        // debug(x, y);
        // debug(curLevel, curEx);

        for (int d = 0; d < 4; d++) {
            int nx = x + dx[d], ny = y + dy[d];
            if (valid(nx, ny)) {
                vis[nx][ny] = true;
                if (grid[nx][ny] == -2) {
                    dest = true;
                }
                else if (grid[nx][ny] >= 0) {
                    pq.emplace(tuple(grid[nx][ny], nx, ny));
                }
            }
        }


        if (pq.empty()) {
            break;
        }


        auto [ex, nx, ny] = pq.top(); pq.pop();

        if (ex >= curLevel) {
            break;
        }

        while (curLevel < 10001 && ex > 0 && curEx + ex >= curLevel) {
            ex -= curLevel - curEx;
            curEx = 0;
            ++curLevel;
        }

        curEx += ex;

        tie(x, y) = pair(nx, ny);
    }

    // debug(curLevel, curEx, dest);

    // for (int i = 0; i < n; i++) {
    //     for (int j = 0; j < m; j++) {
    //         vis[i][j] = vis[i][j] == 0 ? 'U' : 'V';
    //     }
    //     debug(vis[i]);
    // }

    // debug(pq);

    if (dest && curLevel >= goalLevel) {
        cout << "O" << '\n';
    }
    else {
        cout << "X" << '\n';
    }



















    return 0;
}