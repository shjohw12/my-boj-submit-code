#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

const int mod = int(1e9) + 7;

int n, m;
string s;
int dp[300][300 * 25 + 5][2];


int solve(int x, int y, bool z) {
    if (x == n) {
        if (y == 0) {
            return 1;
        }
        return z ? 1 : 0;
    }

    int &ret = dp[x][y][z];

    if (~ret) {
        return ret;
    }

    ret = 0;

    char i = s[x];

    for (; i < 'z'; i++) {
        ret += solve(x + 1, y, z);
        if (ret >= mod) {
            ret -= mod;
        }
        if (y == 0) {
            break;
        }
        --y;
    }

    if (i == 'z') {
        ret += solve(x + 1, y, 1);
        if (ret >= mod) {
            ret -= mod;
        }
    }

    return ret;
}


signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    cin >> n >> m >> s;
    m = min(m, 300LL * 25);

    memset(dp, -1, sizeof(dp));


    cout << solve(0, m, 0) << '\n';


    return 0;
}