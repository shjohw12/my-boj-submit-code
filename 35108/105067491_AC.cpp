#include <bits/stdc++.h>
using namespace std;
 
const int trips[4][3] = {{0, 1, 2}, {0, 1, 3}, {0, 2, 3}, {1, 2, 3}};
const int ex[4] = {3, 2, 1, 0};
 
vector<vector<short>> adj;
vector<pair<short, short>> edges;
vector<short> deg;
vector<vector<char>> con;
vector<vector<short>> same2;
vector<vector<vector<short>>> same3;
bitset<250LL * 250 * 250 * 250> bs;
 
const long long bs3 = 250LL * 250 * 250;
const long long bs2 = 250LL * 250;
const long long bs1 = 250LL;
 
void sort3(array<short, 3> &a)
{
    sort(a.begin(), a.end());
}
 
int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
 
    int n, m;
    cin >> n >> m;
 
    adj.resize(n);
    edges.resize(m);
    deg.resize(n);
    con.resize(n);
    for (int i = 0; i < n; i++)
    {
        con[i].resize(n);
    }
    same2.resize(n);
    for (int i = 0; i < n; i++)
    {
        same2[i].resize(n - i);
    }
    same3.resize(n);
    for (int i = 0; i < n; i++)
    {
        same3[i].resize(n - i);
    }
    for (int i = 0; i < n; i++)
    {
        for (int j = i + 1; j < n; j++)
        {
            same3[i][j - i].resize(n - j);
        }
    }
 
    for (int i = 0; i < m; i++)
    {
        int u, v;
        cin >> u >> v;
        --u, --v;
        adj[u].push_back(v);
        adj[v].push_back(u);
        edges[i] = {u, v};
        con[u][v] = con[v][u] = true;
        deg[u]++, deg[v]++;
    }
 
    array<short, 3> a;
    for (int i = 0; i < n; i++)
    {
        int size = adj[i].size();
        for (int j = 0; j < size; j++)
        {
            short a1 = adj[i][j];
            for (int k = j + 1; k < size; k++)
            {
                short a2 = adj[i][k];
                for (int l = k + 1; l < size; l++)
                {
                    short a3 = adj[i][l];
                    a = {a1, a2, a3};
                    sort3(a);
                    same3[a[0]][a[1] - a[0]][a[2] - a[1]]++;
                }
            }
        }
 
        for (int j = 0; j < size; j++)
        {
            short a1 = adj[i][j];
            for (int k = j + 1; k < size; k++)
            {
                short a2 = adj[i][k];
                if (a1 > a2)
                {
                    same2[a2][a1 - a2]++;
                }
                else
                {
                    same2[a1][a2 - a1]++;
                }
            }
        }
    }
 
    long long res = 0;
 
    vector<short> v;
    vector<short> dv;
    for (int i = 0; i < m; i++)
    {
        auto [a, b] = edges[i];
        for (int j = i + 1; j < m; j++)
        {
            auto [c, d] = edges[j];
            v = {a, b, c, d};
            sort(v.begin(), v.end());
            v.erase(unique(v.begin(), v.end()), v.end());
 
            if (v.size() < 4)
            {
                continue;
            }
 
            if (n < 250)
            {
                long long idx = v[0] * bs3 + v[1] * bs2 + v[2] * bs1 + v[3];
 
                if (bs.test(idx))
                {
                    continue;
                }
 
                bs.set(idx, true);
            }
 
            // a - c & b - d
            if (con[a][c] && con[b][d])
            {
                dv = v;
                for (auto &x : dv)
                {
                    x = deg[x] - 2 - ((x == a) || (x == d) ? con[a][d] : con[b][c]);
                }
 
                for (int t = 0; t < 4; t++)
                {
                    int ii = trips[t][0];
                    int jj = trips[t][1];
                    int kk = trips[t][2];
 
                    short v1 = v[ii];
                    short v2 = v[jj];
                    short v3 = v[kk];
                    short v4 = v[ex[t]]; // 제외된 거
 
                    res += 1LL * dv[ii] * dv[jj] * dv[kk];
 
                    // ii, jj
                    res -= (same2[v1][v2 - v1] - (con[v1][v3] && con[v2][v3]) - (con[v1][v4] && con[v2][v4])) * 1LL * dv[kk];
 
                    // ii, kk
                    res -= (same2[v1][v3 - v1] - (con[v1][v2] && con[v3][v2]) - (con[v1][v4] && con[v3][v4])) * 1LL * dv[jj];
 
                    // jj, kk
                    res -= (same2[v2][v3 - v2] - (con[v2][v1] && con[v3][v1]) - (con[v2][v4] && con[v3][v4])) * 1LL * dv[ii];
 
                    res += (same3[v1][v2 - v1][v3 - v2] - (con[v1][v4] && con[v2][v4] && con[v3][v4])) << 1;
                }
            }
 
            // a - d & b - c
            if (con[a][d] && con[b][c])
            {
                dv = v;
                for (auto &x : dv)
                {
                    x = deg[x] - 2 - ((x == a) || (x == c) ? con[a][c] : con[b][d]);
                }
 
                for (int t = 0; t < 4; t++)
                {
                    int ii = trips[t][0];
                    int jj = trips[t][1];
                    int kk = trips[t][2];
 
                    short v1 = v[ii];
                    short v2 = v[jj];
                    short v3 = v[kk];
                    short v4 = v[ex[t]]; // 제외된 거
 
                    res += 1LL * dv[ii] * dv[jj] * dv[kk];
 
                    // ii, jj
                    res -= (same2[v1][v2 - v1] - (con[v1][v3] && con[v2][v3]) - (con[v1][v4] && con[v2][v4])) * 1LL * dv[kk];
 
                    // ii, kk
                    res -= (same2[v1][v3 - v1] - (con[v1][v2] && con[v3][v2]) - (con[v1][v4] && con[v3][v4])) * 1LL * dv[jj];
 
                    // jj, kk
                    res -= (same2[v2][v3 - v2] - (con[v2][v1] && con[v3][v1]) - (con[v2][v4] && con[v3][v4])) * 1LL * dv[ii];
 
                    res += (same3[v1][v2 - v1][v3 - v2] - (con[v1][v4] && con[v2][v4] && con[v3][v4])) << 1;
                }
            }
 
            if (n < 250)
            {
                if (con[a][c] && con[a][d] && con[b][c] && con[b][d])
                {
                    dv = v;
                    for (auto &x : dv)
                    {
                        x = deg[x] - 3;
                    }
 
                    for (int t = 0; t < 4; t++)
                    {
                        int ii = trips[t][0];
                        int jj = trips[t][1];
                        int kk = trips[t][2];
 
                        short v1 = v[ii];
                        short v2 = v[jj];
                        short v3 = v[kk];
                        short v4 = v[ex[t]]; // 제외된 거
 
                        res += 1LL * dv[ii] * dv[jj] * dv[kk];
 
                        // ii, jj
                        res -= (same2[v1][v2 - v1] - (con[v1][v3] && con[v2][v3]) - (con[v1][v4] && con[v2][v4])) * 1LL * dv[kk];
 
                        // ii, kk
                        res -= (same2[v1][v3 - v1] - (con[v1][v2] && con[v3][v2]) - (con[v1][v4] && con[v3][v4])) * 1LL * dv[jj];
 
                        // jj, kk
                        res -= (same2[v2][v3 - v2] - (con[v2][v1] && con[v3][v1]) - (con[v2][v4] && con[v3][v4])) * 1LL * dv[ii];
 
                        res += (same3[v1][v2 - v1][v3 - v2] - (con[v1][v4] && con[v2][v4] && con[v3][v4])) << 1;
                    }
                }
            }
        }
    }
 
    cout << (n < 250 ? res : res / 2) << '\n';
 
    return 0;
}
