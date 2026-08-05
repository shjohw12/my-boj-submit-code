#include<bits/stdc++.h>

using namespace std;

int N, Q;
vector<int> score;
vector<int> lv;
vector<vector<int>> adj;
vector<int> par;
vector<int> sub_score;

int table[20][100100];

void dfs(int cur) {
    sub_score[cur] = score[cur];
    for (auto nxt: adj[cur]) {
        if (nxt != par[cur]) {
            par[nxt] = cur;
            lv[nxt] = lv[cur] + 1;
            dfs(nxt);
            sub_score[cur] += sub_score[nxt];
        }
    }
}

int getlca(int a, int b) {
    if (lv[a] < lv[b]) {
        swap(a, b);
    }
    for (int i = 19; i >= 0; i--) {
        int p = table[i][a];
        if (lv[b] <= lv[p]) {
            a = p;
        }
    }

    if (a == b) {
        return a;
    }

    for (int i = 19; i >= 0; i--) {
        if (table[i][a] != table[i][b]) {
            a = table[i][a];
            b = table[i][b];
        }
    }

    return table[0][a];
}

int get(int r, int v) {
    for (int i = 19; i >= 0; i--) {
        int p = table[i][r];
        if (lv[v] < lv[p]) {
            r = p;
        }
    }
    return r;
}

void Main(int testCase) {
    cin >> N >> Q;
    score.resize(N);
    lv.resize(N);
    adj.resize(N);
    par.resize(N);
    sub_score.resize(N);

    for (auto &x: score) {
        cin >> x;
    }

    for (int i = 0; i < N - 1; i++) {
        int a, b;
        cin >> a >> b;
        --a;
        --b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    dfs(0);

    for (int i = 0; i < N; i++) {
        table[0][i] = par[i];
    }

    for (int i = 1; i < 20; i++) {
        for (int j = 0; j < N; j++) {
            table[i][j] = table[i - 1][table[i - 1][j]];
        }
    }

    while (Q--) {
        int r, v;
        cin >> r >> v;
        --r, --v;

        if (r == v) {
            cout << sub_score[0] << '\n';
            continue;
        }

        int lca = getlca(r, v);

        if (lca == v) {
            cout << sub_score[0] - sub_score[get(r, v)] << '\n';
        } else {
            cout << sub_score[v] << '\n';
        }
    }
}

int main() {
#ifdef LOCAL
    freopen("input.txt", "r", stdin);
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