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














char A[55][55];
bool dp[55][55][55][55];
int block[55][55];

int res[55][55];
int ans[55][55];

int rsum(int i, int j, int x, int y) {
    int ii = i + x - 1, jj = j + y - 1;
    return block[ii][jj] - block[i - 1][jj] - block[ii][j - 1] + block[i - 1][j - 1];
}

const int dx[] = { -1, 0, 0, 1 };
const int dy[] = { 0, -1, 1, 0 };


signed main() {
#ifdef LOCAL
    freopen("debug.txt", "w", stderr);
    freopen("output.txt", "w", stdout);
#endif
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout << fixed << setprecision(20);






    int n, m; cin >> n >> m;
    for (int i = 1; i <= n; i++) {
        cin >> (A[i] + 1);
    }

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            if (A[i][j] == 'A') {
                dp[1][1][i][j] = true;
            }
            if (A[i][j] == 'X') {
                block[i][j] = 1;
            }
        }
    }

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            block[i][j] += block[i - 1][j] + block[i][j - 1] - block[i - 1][j - 1];
        }
    }



    for (int x = 1; x <= n; x++) {
        for (int y = 1; y <= m; y++) {
            for (int i = 1; i <= n; i++) {
                for (int j = 1; j <= m; j++) {
                    if (i + x - 1 > n || j + y - 1 > m || dp[x][y][i][j] == false) {
                        continue;
                    }

                    // 위로 늘리기
                    if (i >= 2 && rsum(i - 1, j, x + 1, y) == 0) {
                        int ii = i - 1, jj = j, xx = x + 1, yy = y;
                        for (int d = 0; d < 4; d++) {
                            int iii = ii + dx[d], jjj = jj + dy[d];
                            if (iii >= 1 && jjj >= 1 && iii + xx - 1 <= n && jjj + yy - 1 <= m && rsum(iii, jjj, xx, yy) == 0) {
                                dp[xx][yy][iii][jjj] = true;
                            }
                        }
                    }

                    // 아래로 늘리기
                    if (i + x - 1 < n && rsum(i, j, x + 1, y) == 0) {
                        int ii = i, jj = j, xx = x + 1, yy = y;
                        for (int d = 0; d < 4; d++) {
                            int iii = ii + dx[d], jjj = jj + dy[d];
                            if (iii >= 1 && jjj >= 1 && iii + xx - 1 <= n && jjj + yy - 1 <= m && rsum(iii, jjj, xx, yy) == 0) {
                                dp[xx][yy][iii][jjj] = true;
                            }
                        }
                    }

                    // 왼쪽 늘리기
                    if (j >= 2 && rsum(i, j - 1, x, y + 1) == 0) {
                        int ii = i, jj = j - 1, xx = x, yy = y + 1;
                        for (int d = 0; d < 4; d++) {
                            int iii = ii + dx[d], jjj = jj + dy[d];
                            if (iii >= 1 && jjj >= 1 && iii + xx - 1 <= n && jjj + yy - 1 <= m && rsum(iii, jjj, xx, yy) == 0) {
                                dp[xx][yy][iii][jjj] = true;
                            }
                        }
                    }

                    // 오른쪽 늘리기
                    if (j + y - 1 < m && rsum(i, j, x, y + 1) == 0) {
                        int ii = i, jj = j, xx = x, yy = y + 1;
                        for (int d = 0; d < 4; d++) {
                            int iii = ii + dx[d], jjj = jj + dy[d];
                            if (iii >= 1 && jjj >= 1 && iii + xx - 1 <= n && jjj + yy - 1 <= m && rsum(iii, jjj, xx, yy) == 0) {
                                dp[xx][yy][iii][jjj] = true;
                            }
                        }
                    }



                }
            }
        }
    }


    debug(dp[1][2][1][4]);

    for (int x = 1; x <= n; x++) {
        for (int y = 1; y <= m; y++) {
            for (int i = 1; i <= n; i++) {
                for (int j = 1; j <= m; j++) {
                    if (dp[x][y][i][j]) {
                        // debug(i, j, x, y);
                        res[i][j] += 1;
                        res[i + x][j] -= 1;
                        res[i][j + y] -= 1;
                        res[i + x][j + y] += 1;
                    }
                }
            }
        }
    }

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            ans[i][j] = res[i][j] + ans[i - 1][j] + ans[i][j - 1] - ans[i - 1][j - 1];
            cout << (ans[i][j] > 0 ? 'Y' : 'N');
        }
        cout << '\n';
    }













    return 0;
}