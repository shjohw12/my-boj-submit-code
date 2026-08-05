#include<bits/stdc++.h>

using namespace std;

int N;
vector<vector<int>> mat;
vector<vector<pair<int, int>>> adj;
vector<int> res;

void dfs(int cur) {
    while (1) {
        while (!adj[cur].empty() && adj[cur].back().second == -1) {
            adj[cur].pop_back();
        }
        if (adj[cur].empty()) {
            break;
        }

        auto [nxt, ridx] = adj[cur].back();
        adj[cur].pop_back();

        adj[nxt][ridx].second = -1;
        dfs(nxt);
    }

    res.push_back(cur);
}

void Main(int testCase) {
    cin >> N;
    mat.resize(N);
    for (auto &x: mat) {
        x.resize(N);
        for (int j = 0; j < N; j++) {
            cin >> x[j];
        }
    }

    adj.resize(N);

    for (int i = 0; i < N; i++) {
        for (int j = i + 1; j < N; j++) {
            for (int k = 0; k < mat[i][j]; k++) {
                adj[i].emplace_back(j, (int) ((adj[j]).size()));
                adj[j].emplace_back(i, (int) ((adj[i]).size()) - 1);
            }
        }
    }

    for (int i = 0; i < N; i++) {
        if ((int) ((adj[i]).size()) % 2 != 0) {
            cout << -1 << '\n';
            return;
        }
    }

    dfs(0);
    for (auto x: res) {
        cout << x + 1 << ' ';
    }
    cout << '\n';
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