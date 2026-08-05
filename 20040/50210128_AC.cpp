#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;

int par[500500];

int Find(int x) {
    if (par[x] == -1) {
        return x;
    }
    par[x] = Find(par[x]);
    return par[x];
}

bool Union(int x, int y) {
    x = Find(x), y = Find(y);
    if (x == y) {
        return true;
    }
    par[x] = y;
    return false;
}

signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    memset(par, -1, sizeof(par));

    int n, m; cin >> n >> m;
    for (int t = 1; t <= m; t++) {
        int a, b; cin >> a >> b;
        if (Union(a, b)) {
            cout << t << '\n';
            return 0;
        }
    }


    cout << 0 << '\n';



    return 0;
}
