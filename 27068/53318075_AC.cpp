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








    int n, m, K, X; cin >> n >> m >> K >> X;

    vector<vector<int>> org_grid(n, vector<int>(m));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            cin >> org_grid[i][j];
        }
    }


    const int dx[] = { -1,0,0,1 };
    const int dy[] = { 0,-1,1,0 };

    auto valid = [&](int x, int y)->bool {
        return x >= 0 && x < n&& y >= 0 && y < m;
    };

    int res = -1;

    vector<pair<int, int>> que;
    que.reserve(250000);

    for (int le = 0, ri = X; le <= ri;) {
        int mid = (le + ri) / 2;
        debug(mid);

        auto grid = org_grid;

        bool ok = true;

        int used = 0;




        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                que.clear();

                que.emplace_back(i, j);

                for (int top = 0; top < sz(que); top++) {
                    auto [x, y] = que[top];
                    debug(que);
                    for (int d = 0; d < 4; d++) {
                        int nx = x + dx[d], ny = y + dy[d];
                        if (valid(nx, ny)) {
                            debug(abs(grid[x][y] - grid[nx][ny]));

                            if (abs(grid[x][y] - grid[nx][ny]) > mid) {
                                int small = grid[x][y];
                                int big = grid[nx][ny];
                                if (small > big) {
                                    swap(small, big);
                                }
                                if (big - small > mid) {
                                    if (X - big > mid) {
                                        assert(grid[x][y] != X && grid[nx][ny] != X);
                                        grid[x][y] = grid[nx][ny] = X;
                                        used += 2;
                                        que.emplace_back(nx, ny);
                                    }
                                    else {
                                        if (grid[x][y] == small) {
                                            assert(grid[x][y] != X);
                                            grid[x][y] = X;
                                            que.emplace_back(x, y);
                                        }
                                        else {
                                            assert(grid[nx][ny] != X);
                                            grid[nx][ny] = X;
                                            que.emplace_back(nx, ny);
                                        }
                                        ++used;
                                    }

                                    if (used > K) {
                                        ok = false;
                                        break;
                                    }
                                }
                            }
                        }
                        if (ok == false) {
                            break;
                        }
                    }
                    if (ok == false) {
                        break;
                    }
                }

                if (ok == false) {
                    break;
                }
            }

            if (ok == false) {
                break;
            }
        }


        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                que.clear();

                que.emplace_back(i, j);

                for (int top = 0; top < sz(que); top++) {
                    auto [x, y] = que[top];
                    debug(que);
                    for (int d = 0; d < 4; d++) {
                        int nx = x + dx[d], ny = y + dy[d];
                        if (valid(nx, ny)) {
                            debug(abs(grid[x][y] - grid[nx][ny]));

                            if (abs(grid[x][y] - grid[nx][ny]) > mid) {
                                int small = grid[x][y];
                                int big = grid[nx][ny];
                                if (small > big) {
                                    swap(small, big);
                                }
                                if (big - small > mid) {
                                    if (X - big > mid) {
                                        assert(grid[x][y] != X && grid[nx][ny] != X);
                                        grid[x][y] = grid[nx][ny] = X;
                                        used += 2;
                                        que.emplace_back(nx, ny);
                                    }
                                    else {
                                        if (grid[x][y] == small) {
                                            assert(grid[x][y] != X);
                                            grid[x][y] = X;
                                            que.emplace_back(x, y);
                                        }
                                        else {
                                            assert(grid[nx][ny] != X);
                                            grid[nx][ny] = X;
                                            que.emplace_back(nx, ny);
                                        }
                                        ++used;
                                    }

                                    if (used > K) {
                                        ok = false;
                                        break;
                                    }
                                }
                            }
                        }
                        if (ok == false) {
                            break;
                        }
                    }
                    if (ok == false) {
                        break;
                    }
                }

                if (ok == false) {
                    break;
                }
            }

            if (ok == false) {
                break;
            }
        }

        debug(ok);
        if (ok) {
            res = mid;
            ri = mid - 1;
        }
        else {
            le = mid + 1;
        }
    }


    assert(res != -1);


    cout << res << '\n';















    return 0;
}