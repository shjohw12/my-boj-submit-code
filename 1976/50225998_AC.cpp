#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;

int par[205];


int Find(int x) {
    if (par[x] == -1) {
        return x;
    }
    par[x] = Find(par[x]);
    return par[x];
}

void Union(int x, int y) {
    x = Find(x), y = Find(y);
    if (x != y) {
        par[x] = y;
    }
}

signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0);


    int n, m; cin >> n >> m;

    memset(par, -1, sizeof(par));

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            int a; cin >> a;
            if (a == 1) {
                Union(i, j);
            }
        }
    }

    vector<int> cities(m);
    for (auto& x : cities) {
        cin >> x;
    }

    int x = Find(cities[0]);

    for (int i = 1; i < sz(cities); i++) {
        int y = Find(cities[i]);

        if (x != y) {
            cout << "NO" << '\n';
            return 0;
        }
    }


    cout << "YES" << '\n';




    return 0;
}
