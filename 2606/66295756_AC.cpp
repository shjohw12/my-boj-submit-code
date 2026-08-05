#include<bits/stdc++.h>

using namespace std;

int N, M;
vector<vector<int>> adj;
vector<char> vis;

int cnt = 0;

void dfs(int cur) {
    vis[cur] = true;
    ++cnt;
    for (auto nxt: adj[cur]) {
        if (!vis[nxt]) {
            dfs(nxt);
        }
    }
}

void Main(int testCase) {
    cin >> N >> M;
    adj.resize(N);
    vis.resize(N);

    while (M--) {
        int a, b;
        cin >> a >> b;
        --a, --b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    dfs(0);

    cout << cnt - 1 << "\n";
}

int main() {
#ifdef LOCAL
    freopen("01.in", "r", stdin);
#endif

    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << fixed << setprecision(20);

    int TestCase = 1;
//    cin >> TestCase;
    for (int testCase = 0; testCase < TestCase; testCase++) {
        Main(testCase);
    }

    return 0;
}