#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;




int n, k;
vector<pi> adj[200200];
map<int, int> ma[200200];
int dx[200200];
int dy[200200];


int res = inf;


void dfs(int cur, int p = -1) {

    ma[cur][0] = 0;
    for (auto [nxt, w] : adj[cur]) {
        if (nxt == p) {
            continue;
        }
        dfs(nxt, cur);
        if (sz(ma[nxt]) < sz(ma[cur])) {
            for (auto [x, y] : ma[nxt]) {
                auto it = ma[cur].find(k - x - w - dx[nxt] - dx[cur]);
                if (it != ma[cur].end()) {
                    res = min(res, it->second + dy[nxt] + y + dy[cur] + 1);
                }
            }
            for (auto [x, y] : ma[nxt]) {
                auto it = ma[cur].find(x + dx[nxt] + w - dx[cur]);
                if (it != ma[cur].end()) {
                    if (y + 1 + dy[nxt] < it->second + dy[cur]) {
                        it->second = y + 1 + dy[nxt] - dy[cur];
                    }
                }
                else {
                    ma[cur][x + dx[nxt] + w - dx[cur]] = y + 1 + dy[nxt] - dy[cur];
                }
            }
        }
        else {
            for (auto [x, y] : ma[cur]) {
                auto it = ma[nxt].find(k - x - w - dx[nxt] - dx[cur]);
                if (it != ma[nxt].end()) {
                    res = min(res, it->second + dy[nxt] + y + dy[cur] + 1);
                }
            }

            for (auto [x, y] : ma[cur]) {
                auto it = ma[nxt].find(x + dx[cur] - w - dx[nxt]);
                if (it != ma[nxt].end()) {
                    if (y + dy[cur] - 1 < it->second + dy[nxt]) {
                        it->second = y + dy[cur] - 1 - dy[nxt];
                    }
                }
                else {
                    ma[nxt][x + dx[cur] - w - dx[nxt]] = y + dy[cur] - 1 - dy[nxt];
                }
            }

            swap(ma[cur], ma[nxt]);
            swap(dx[cur], dx[nxt]);
            swap(dy[cur], dy[nxt]);
            dx[cur] += w;
            dy[cur] += 1;
        }
    }
}





signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0);


    cin >> n >> k;
    for (int i = 1; i < n; i++) {
        int a, b, c; cin >> a >> b >> c;
        adj[a].emplace_back(b, c);
        adj[b].emplace_back(a, c);
    }


    dfs(0);

    if (res == inf) {
        res = -1;
    }


    cout << res << '\n';



    return 0;
}