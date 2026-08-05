#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;



int a[1010], b[1010], dp[1010][1010];

int sq(int x) {
    return x * x;
}

int solve(int x, int y) {
    int &ret = dp[x][y];
    if (~ret) {
        return ret;
    }

    ret = inf;

    if (x != 0) {
        ret = min(ret, solve(x - 1, y) + sq(a[x] - b[y]));
    }

    if (y != 0) {
        ret = min(ret, solve(x, y - 1) + sq(a[x] - b[y]));
    }

    if (x != 0 && y != 0) {
        ret = min(ret, solve(x - 1, y - 1) + sq(a[x] - b[y]));
    }

    return ret;
}


signed main() {
    ios::sync_with_stdio(0); cin.tie(0);


    int n; cin >> n;
    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }
    for (int i = 0; i < n; i++) {
        cin >> b[i];
    }

    memset(dp, -1, sizeof(dp));
    dp[0][0] = sq(a[0] - b[0]);


    cout << solve(n - 1, n - 1) << '\n';






    return 0;
}