#include <bits/stdc++.h>
using namespace std;
 
vector<tuple<int, int, int>> adj[2 * 502 * 502];
pair<long long, int> dist[2 * 502 * 502];
priority_queue<pair<pair<long long, int>, int>, vector<pair<pair<long long, int>, int>>, greater<pair<pair<long long, int>, int>>> pq;
 
int ga(int x)
{
    return 2 * x;
}
 
int se(int x)
{
    return 2 * x + 1;
}
 
int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
 
    int N;
    cin >> N;
 
    memset(dist, 0x3f, sizeof(dist));
 
    for (int i = 0; i < N; i++)
    {
        // 가로 간선
        for (int j = 0; j < N - 1; j++)
        {
            int left = i * N + j;
            int right = left + 1;
 
            int d;
            cin >> d;
 
            adj[ga(left)].emplace_back(ga(right), d, 0);
            adj[se(left)].emplace_back(ga(right), d, left ? -1 : 0);
 
            adj[ga(right)].emplace_back(ga(left), d, 0);
            adj[se(right)].emplace_back(ga(left), d, -1);
        }
 
        // 세로 간선
        if (i == N - 1)
        {
            continue;
        }
 
        for (int j = 0; j < N; j++)
        {
            int up = i * N + j;
            int down = up + N;
 
            int d;
            cin >> d;
 
            adj[se(up)].emplace_back(se(down), d, 0);
            adj[ga(up)].emplace_back(se(down), d, up ? -1 : 0);
 
            adj[se(down)].emplace_back(se(up), d, 0);
            adj[ga(down)].emplace_back(se(up), d, -1);
        }
    }
 
    dist[0] = pair(0, 0);
    pq.emplace(dist[0], 0);
 
    while (!pq.empty())
    {
        auto [_, cur] = pq.top();
        pq.pop();
 
        auto [curd, curp] = _;
 
        for (auto [nxt, d, p] : adj[cur])
        {
            if (pair(curd + d, curp + p) < dist[nxt])
            {
                dist[nxt] = {curd + d, curp + p};
                pq.emplace(dist[nxt], nxt);
            }
        }
    }
 
    auto [resd, resp] = min(dist[2 * (N * N - 1)], dist[2 * (N * N - 1) + 1]);
 
    cout << resd << ' ' << -resp << '\n';
 
    return 0;
}
