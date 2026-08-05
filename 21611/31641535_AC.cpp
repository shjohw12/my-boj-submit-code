#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

const int dx[] = { 0, 1, 0, -1 };
const int dy[] = { -1, 0, 1, 0 };



signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n, M; cin >> n >> M;

    vector<vector<int>> Idx(n, vector<int>(n));

    for (int i = n / 2, j = n / 2, idx = 0, d = 0, t = 1, tt = -1; idx < n * n; idx++) {
        Idx[i][j] = idx;

        i += dx[d], j += dy[d];

        if (tt < 0) {
            ++tt;
            if (tt == 0) {
                tt = t;
                d = (d + 1) % 4;
            }
        }
        else if (tt > 0) {
            --tt;
            if (tt == 0) {
                ++t;
                tt = -t;
                d = (d + 1) % 4;
            }
        }
        else throw;
    }

    vector<pi> v;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            int a; cin >> a;
            if (a) {
                v.push_back(pi(Idx[i][j], a));
            }
        }
    }

    sort(all(v));

    vector<int> bead;
    for (auto [_, a] : v) bead.push_back(a);

    int res = 0;

    while (M--) {
        int d, s; cin >> d >> s;
        if (d == 1) d = 3;
        else if (d == 2) d = 1;
        else if (d == 3) d = 0;
        else if (d == 4) d = 2;
        else throw;

        for (int i = n / 2, j = n / 2, k = 0; k <= s; k++) {
            if (k) {
                if (Idx[i][j] <= sz(bead)) {
                    bead[Idx[i][j] - 1] = -1;
                }
            }
            i += dx[d], j += dy[d];
        }

        vector<pi> nxt;

        for (auto i : bead) {
            if (i == -1) continue;
            if (sz(nxt) && nxt.back().second == i) ++nxt.back().first;
            else nxt.push_back(pi(1, i));
        }

        while (1) {
            vector<pi> nnxt;
            bool b = 1;
            for (auto [i, j] : nxt) {
                if (i >= 4) {
                    res += i * j;
                    b = 0;
                    continue;
                }
                if (sz(nnxt) && nnxt.back().second == j) nnxt.back().first += i;
                else nnxt.push_back(pi(i, j));
            }
            swap(nxt, nnxt);
            if (b) break;
        }

        vector<int> bead_nxt;

        for (auto [i, j] : nxt) {
            bead_nxt.push_back(i);
            if (sz(bead_nxt) == n * n - 1) break;
            bead_nxt.push_back(j);
            if (sz(bead_nxt) == n * n - 1) break;
        }

        swap(bead, bead_nxt);
    }


    cout << res << '\n';


    return 0;
}