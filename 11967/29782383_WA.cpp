#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;
const int dx[] = {-1, 0, 0, 1};
const int dy[] = {0, -1, 1, 0};

bool vis[10010];
bool on[10010];
vector<int> sw[10010];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n,m; cin>>n>>m;
    while (m--) {
        int x,y,a,b; cin>>x>>y>>a>>b;
        --x, --y, --a, --b;
        int st = x*n + y;
        int en = a*n + b;
        sw[st].push_back(en);
    }

    int res = 1;
    on[0] = 1;

    function<void(int)> dfs = [&](int cur) {
        vis[cur] = 1;
        for (auto i : sw[cur]) {
            if (!on[i]) {
                on[i] = 1;
                ++res;
            }
        }
        int x = cur/n, y = cur%n;
        for (int k=0; k<4; k++) {
            int nx = x + dx[k], ny = y + dy[k];
            if (nx < 0 || nx >= n || ny < 0 || ny >= n) continue;
            int nxt = nx * n + ny;
            if (on[nxt] && !vis[nxt]) dfs(nxt);
        }
    };

    dfs(0);

    cout<<res<<'\n';

    return 0;
}