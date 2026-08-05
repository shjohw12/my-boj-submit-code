#include <bits/stdc++.h>
using namespace std;

vector<vector<pair<int, int>>> adj;
vector<int> par;
int lv[200200];

void dfs(int x)
{
    for (auto [_, nxt] : adj[x])
    {
        if (par[x] == nxt)
        {
            continue;
        }
        par[nxt] = x;
        dfs(nxt);
        lv[x] = max(lv[x], lv[nxt]);
    }
    lv[x]++;
}

void sol(int x)
{
    for (auto [_, nxt] : adj[x])
    {
        if (par[x] == nxt)
        {
            continue;
        }
        par[nxt] = x;
        sol(nxt);
    }

    cout << x + 1 << ' ';
}

int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n;
    cin >> n;
    adj.resize(n);
    par.resize(n, -1);

    for (int i = 0; i < n - 1; i++)
    {
        int a, b;
        cin >> a >> b;
        --a, --b;
        adj[a].emplace_back(0, b);
        adj[b].emplace_back(0, a);
    }

    dfs(0);

    for (int i = 0; i < n; i++)
    {
        for (auto &[nxtLv, nxt] : adj[i])
        {
            nxtLv = -lv[nxt];
        }
        sort(adj[i].begin(), adj[i].end());
    }

    sol(0);

    cout << '\n';

    return 0;
}