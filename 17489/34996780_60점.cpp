#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;



const int dx[] = { -1,0,0,1 }, dy[] = { 0, -1,1,0 };



signed main() {
    ios::sync_with_stdio(0); cin.tie(0);



    int n, m, L; cin >> n >> m >> L;
    string s; cin >> s;
    vector<int> adj(26, -1);
    for (int i = 0; i < L; i++) {
        int cur = s[i] - 'A';
        int nxt = s[(i + 1) % L] - 'A';
        adj[cur] = nxt;
    }

    vector<string> B(n);
    for (auto &i : B) {
        cin >> i;
    }
    vector<vector<int>> A(n, vector<int>(m));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            A[i][j] = B[i][j] - 'A';
        }
    }


    vector<vector<int>> dist(n, vector<int>(m, inf));
    dist[0][0] = 0;

    for (int tt = n * m - 1; tt >= 1; tt--) {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                for (int k = 0; k < 4; k++) {
                    int nx = i + dx[k], ny = j + dy[k];
                    if (nx >= 0 && nx < n && ny >= 0 && ny < m && adj[A[i][j]] == A[nx][ny]) {
                        dist[nx][ny] = min(dist[nx][ny], dist[i][j] - 1);
                    }
                }
            }
        }
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            for (int k = 0; k < 4; k++) {
                int nx = i + dx[k], ny = j + dy[k];
                if (nx >= 0 && nx < n && ny >= 0 && ny < m && adj[A[i][j]] == A[nx][ny]) {
                    if (dist[i][j] - 1 < dist[nx][ny]) {
                        cout << -1 << '\n';
                        return 0;
                    }
                }
            }
        }
    }

    int mx = -1;
    pi res = pi(-1, -1);

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (dist[i][j] <= 0) {
                int d = -dist[i][j];
                if ((d + 1) % L == 0) {
                    if ((d + 1) / L > mx) {
                        mx = (d + 1) / L;
                        res = pi(i + 1, j + 1);
                    }
                }
            }
        }
    }

    if (mx == -1) {
        cout << -1 << '\n';
        return 0;
    }

    cout << mx << '\n';
    cout << res.first << ' ' << res.second << '\n';



    return 0;
}