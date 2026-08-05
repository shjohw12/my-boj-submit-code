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
void debug_out() { cerr << endl; }
template<typename Head, typename... Tail>
void debug_out(Head H, Tail... T) { cerr << " " << H, debug_out(T...); }
#define debug(...) cerr << #__VA_ARGS__ << " =", debug_out(__VA_ARGS__)
#else
#define debug(...) 0xF
#endif



char A[2020][2020];
int dist[2020][2020];

const int dx[] = { -1,0,0,1 };
const int dy[] = { 0,-1,1,0 };



signed main() {
#ifdef LOCAL
    freopen("debug", "w", stderr);
#endif
    ios::sync_with_stdio(0);
    cin.tie(0);




    int n, m; cin >> n >> m;

    bool flag = true;

    for (int i = 1; i <= n; i++) {
        cin >> (A[i] + 1);
        if (count(A[i] + 1, A[i] + m + 1, '0') > 0) {
            flag = false;
        }
    }

    if (flag) {
        cout << "0 0" << '\n';
        return 0;
    }


    vector<pi> que;


    memset(dist, 0x3f, sizeof(dist));

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            if (A[i][j] == '0') {
                que.emplace_back(i, j);
                dist[i][j] = 0;
            }
        }
    }

    for (int top = 0; top < sz(que); top++) {
        auto [x, y] = que[top];
        for (int d = 0; d < 4; d++) {
            int nx = x + dx[d], ny = y + dy[d];
            if (A[nx][ny] != 0 && A[nx][ny] != '2' && dist[nx][ny] > dist[x][y] + 1) {
                dist[nx][ny] = dist[x][y] + 1;
                que.emplace_back(nx, ny);
            }
        }
    }


    int CC = 0;

    {
        vector<vector<uint8_t>> vis(n + 5, vector<uint8_t>(m + 5));

        function<void(int, int)> dfs = [&](int x, int y) {
            vis[x][y] = 1;
            for (int d = 0; d < 4; d++) {
                int nx = x + dx[d], ny = y + dy[d];
                if (dist[nx][ny] <= n + m && vis[nx][ny] == 0) {
                    dfs(nx, ny);
                }
            }
        };

        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= m; j++) {
                if (dist[i][j] <= n + m && vis[i][j] == 0) {
                    ++CC;
                    dfs(i, j);
                }
            }
        }
    }

    int res1 = -1, res2 = -1;


    for (int le = 0, ri = n + m; le <= ri;) {
        int mid = (le + ri) / 2;

        int cc = 0, cnt = 0;

        vector<vector<uint8_t>> vis(n + 5, vector<uint8_t>(m + 5));

        function<void(int, int)> dfs = [&](int x, int y) {
            ++cnt;
            vis[x][y] = 1;
            for (int d = 0; d < 4; d++) {
                int nx = x + dx[d], ny = y + dy[d];
                if (dist[nx][ny] <= mid && vis[nx][ny] == 0) {
                    dfs(nx, ny);
                }
            }
        };

        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= m; j++) {
                if (dist[i][j] <= mid && vis[i][j] == 0) {
                    ++cc;
                    dfs(i, j);
                }
            }
        }

        if (cc == CC) {
            res1 = mid;
            res2 = cnt;
            ri = mid - 1;
        }
        else {
            le = mid + 1;
        }


    }


    cout << res1 << ' ' << res2 << '\n';



    return 0;
}