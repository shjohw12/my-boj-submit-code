#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;



vector<int> adj[100100];
char C[100100];

int dp1[100100];
int dp2[100100];

int res = 0;

void dfs(int cur, int p = -1) {

    dp1[cur] = C[cur] == 'R';
    dp2[cur] = C[cur] == 'B';

    for (auto nxt : adj[cur]) {
        if (nxt == p) {
            continue;
        }

        dfs(nxt, cur);

        if (C[cur] == 'R') {
            dp1[cur] += dp1[nxt];
            dp2[cur] += dp2[nxt];
        }

    }

    for (auto nxt : adj[cur]) {
        if (nxt == p) {
            continue;
        }

        if (C[cur] == 'R') {
            res += (dp1[cur] - dp1[nxt]) * dp2[nxt];
        }
        else {
            res += dp1[nxt];
        }

    }
}


signed main() {
    ios::sync_with_stdio(0); cin.tie(0);



    int n; cin >> n;
    for (int i = 1; i < n; i++) {
        int a, b; cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    cin >> (C + 1);


    dfs(1);


    cout << res << '\n';


    return 0;
}