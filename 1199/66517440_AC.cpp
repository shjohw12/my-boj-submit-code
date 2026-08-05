#include<bits/stdc++.h>

using namespace std;

int N;
vector<vector<short>> mat;
vector<vector<tuple<short, short, short>>> adj;
vector<short> deg;
vector<short> res;

void dfs(int cur) {
    while (1) {
        while (!adj[cur].empty() && get<2>(adj[cur].back()) == 0) {
            adj[cur].pop_back();
        }
        if (adj[cur].empty()) {
            break;
        }

        auto &[nxt, ridx, cnt] = adj[cur].back();
        --cnt;
        get<2>(adj[nxt][ridx])--;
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
    deg.resize(N);

    for (int i = 0; i < N; i++) {
        for (int j = i + 1; j < N; j++) {
            deg[i] += mat[i][j];
            deg[j] += mat[i][j];
            adj[i].emplace_back(j, (int) ((adj[j]).size()), mat[i][j]);
            adj[j].emplace_back(i, (int) ((adj[i]).size()) - 1, mat[i][j]);
        }
    }

    for (int i = 0; i < N; i++) {
        if (deg[i] % 2 != 0) {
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