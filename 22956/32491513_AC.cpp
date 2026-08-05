#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

using qi = tuple<int, int, int, int>;


int H[1010][1010];
qi A[1010 * 1010];
int par[1010 * 1010];
bool water[1010][1010];

int Find(int x) {
    return par[x] == -1 ? x : par[x] = Find(par[x]);
}

void Union(int x, int y) {
    x = Find(x), y = Find(y);
    if (x == y) return;
    par[x] = y;
    A[y] = min(A[y], A[x]);
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);


    int n, m, Q; cin >> n >> m >> Q;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            cin >> H[i][j];
            A[i * m + j] = qi(H[i][j], inf, i + 1, j + 1);
        }
    }

    memset(par, -1, sizeof(par));

    for (int i = 0; i < Q; i++) {
        int a, b, c; cin >> a >> b >> c;
        --a, --b;
        water[a][b] = 1;
        H[a][b] -= c;
        int f = Find(a * m + b);
        A[f] = min(A[f], qi(H[a][b], i, a + 1, b + 1));

        if (a > 0 && water[a - 1][b]) {
            Union(a * m + b, (a - 1) * m + b);
        }
        if (a < n - 1 && water[a + 1][b]) {
            Union(a * m + b, (a + 1) * m + b);
        }
        if (b > 0 && water[a][b - 1]) {
            Union(a * m + b, a * m + b - 1);
        }
        if (b < m - 1 && water[a][b + 1]) {
            Union(a * m + b, a * m + b + 1);
        }

        f = Find(a * m + b);

        cout << get<2>(A[f]) << ' ' << get<3>(A[f]) << '\n';
    }


    return 0;
}