#include<bits/stdc++.h>
// #define int ll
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
    vector<int> nxt(26, -1);
    for (int i = 0; i < L; i++) {
        int st = s[i] - 'A';
        int en = s[(i + 1) % L] - 'A';

        nxt[st] = en;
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


    vector<int> dist(n * m, inf);
    dist[0] = 0;

    vector<vector<int>> adj(n * m);

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            for (int k = 0; k < 4; k++) {
                int nx = i + dx[k], ny = j + dy[k];
                if (nx >= 0 && nx < n && ny >= 0 && ny < m && nxt[A[i][j]] == A[nx][ny]) {
                    adj[i * m + j].push_back(nx * m + ny);
                }
            }
        }
    }



    for (int tt = n * m - 1; tt >= 1; tt--) {
        for (int i = 0; i < n * m; i++) {
            for (auto nx : adj[i]) {
                if (dist[nx] > dist[i] - 1) {
                    dist[nx] = dist[i] - 1;
                }
            }
        }
    }

    for (int i = 0; i < n * m; i++) {
        for (auto nx : adj[i]) {
            if (dist[nx] > dist[i] - 1) {
                cout << -1 << '\n';
                return 0;
            }
        }
    }

    int mx = -1;
    pi res = pi(-1, -1);

    for (int i = 0; i < n * m; i++) {
        if (dist[i] != inf) {
            int d = -dist[i];
            if ((d + 1) % L == 0) {
                if ((d + 1) / L > mx) {
                    mx = (d + 1) / L;
                    res = pi(i / m + 1, i % m + 1);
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