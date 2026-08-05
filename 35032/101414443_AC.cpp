#include <bits/stdc++.h>
using namespace std;

vector<tuple<int, int, int>> sqr;
// vector<int> ord;
vector<pair<tuple<int, int, int>, int>> sqr2;

bool iv[2000][2000];

int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n;
    cin >> n;

    sqr.resize(n);
    sqr2.resize(n);
    // ord.resize(n);

    for (int i = 0; i < n; i++)
    {
        // ord[i] = i;
        auto &[x, y, r] = sqr[i];
        cin >> x >> y >> r;
    }

    for (int i = 0; i < n; i++)
    {
        auto [x1, y1, r1] = sqr[i];
        pair<pair<int, int>, pair<int, int>> p = {{x1 - r1, y1 - r1}, {x1 + r1, y1 + r1}};
        // sqr2[i] = {pp, i};
        sqr2[i] = {{x1 - r1, y1 - r1, r1}, i};
        for (int j = i + 1; j < n; j++)
        {
            auto [x2, y2, r2] = sqr[j];
            pair<pair<int, int>, pair<int, int>> q = {{x2 - r2, y2 - r2}, {x2 + r2, y2 + r2}};

            if (q.second.first <= p.first.first)
            {
                continue;
            }

            if (p.second.first <= q.first.first)
            {
                continue;
            }

            if (q.second.second <= p.first.second)
            {
                continue;
            }

            if (p.second.second <= q.first.second)
            {
                continue;
            }

            iv[i][j] = iv[j][i] = true;
        }
    }

    sort(sqr2.begin(), sqr2.end());

    vector<int> selected;

    for (int i = 0; i < n; i++)
    {
        auto [_, idx] = sqr2[i];

        bool ok = true;
        for (auto x : selected)
        {
            if (iv[x][idx])
            {
                ok = false;
                break;
            }
        }

        if (ok)
        {
            selected.push_back(idx);
        }
    }

    cout << selected.size() << '\n';

    for (auto x : selected)
    {
        cout << x + 1 << '\n';
    }

    return 0;
}