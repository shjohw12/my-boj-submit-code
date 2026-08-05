#include<bits/stdc++.h>
// #define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

struct Edge {
    short nxt, ridx;
    char cnt;
};

short work[1010];
vector<Edge> adj[1010];
short deg[1010];
vector<short> post;

void dfs(int cur) {
    for (short &i = work[cur]; i < sz(adj[cur]); i++) {
        auto &[nxt, ridx, cnt] = adj[cur][i];
        if (cnt > 0) {
            --cnt;
            --adj[nxt][ridx].cnt;
            dfs(nxt);
        }
    }
    post.push_back(cur);
}


signed main() {
    ios::sync_with_stdio(0); cin.tie(0);


    int n; cin >> n;
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            int a; cin >> a;
            if (i < j && a > 0) {
                deg[i] += a; deg[j] += a;
                adj[i].push_back({ j, sz(adj[j]), a });
                adj[j].push_back({ i, sz(adj[i]) - 1, a });
            }
        }
    }

    for (int i = 1; i <= n; i++) {
        if (deg[i] & 1) {
            cout << -1 << '\n';
            return 0;
        }
    }

    dfs(1);

    for (auto i : post) {
        cout << i << ' ';
    }
    cout << '\n';




    return 0;
}