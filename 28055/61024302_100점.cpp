#include <bits/stdc++.h>

using namespace std;

vector<int> par;
vector<vector<int>> adj;

vector<int> sub;
vector<vector<int>> subs;

int maxLevel = 0;

void dfs(int cur, int level) {
    maxLevel = max(maxLevel, level);
    sub[cur] = 1;

    for (auto nxt: adj[cur]) {
        dfs(nxt, level + 1);
        sub[cur] += sub[nxt];
    }

    subs[level].push_back(sub[cur]);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    par.resize(n);
    adj.resize(n);
    sub.resize(n);
    subs.resize(n);
    for (int i = 1; i < n; i++) {
        int p;
        cin >> p;
        --p;

        adj[p].push_back(i);
        par[i] = p;
    }

    dfs(0, 0);

    long long res = 0;
    cout << res << ' ';

    vector<int> allSubs;

    for (int i = 0; i <= maxLevel; i++) {
        allSubs.insert(allSubs.end(), subs[i].begin(), subs[i].end());
    }

    std::sort(allSubs.begin(), allSubs.end());

    for (auto x: allSubs) {
        res += x - 1;
        cout << res << ' ';
    }

    cout << '\n';
    return 0;
}
