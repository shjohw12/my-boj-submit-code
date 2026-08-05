#include <bits/stdc++.h>

using namespace std;

vector<vector<int>> adj;
vector<int> vis;
vector<int> ord;

int cur_ord = 1;

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    int N, M, R;
    cin >> N >> M >> R;
    --R;
    adj.resize(N);
    vis.resize(N);
    ord.resize(N);
    while (M--) {
        int a, b;
        cin >> a >> b;
        --a, --b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    for (int i = 0; i < N; i++) {
        sort((adj[i]).begin(), (adj[i]).end());
    }

    // bfs

    queue<int> que;
    vis[R] = 1;
    que.push(R);

    while (!que.empty()) {
        int cur = que.front();
        que.pop();

        ord[cur] = cur_ord;
        cur_ord++;

        for (int i = 0; i < adj[cur].size(); i++) {
            int nxt = adj[cur][i];
            if (vis[nxt] == 0) {
                vis[nxt] = 1;
                que.push(nxt);
            }
        }
    }

    for (int i = 0; i < N; i++) {
        cout << ord[i] << '\n';
    }

    return 0;
}