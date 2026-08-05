#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;



int n, K;
int dp[3030];

int solve(int x) {
    if (x == 0) {
        return 0;
    }

    int &ret = dp[x];
    if (~ret) {
        return ret;
    }

    ret = inf;

    int y = n - x;

    for (int i = 0; i <= min(K, x); i++) {
        if (K - i > y) {
            continue;
        }
        ret = min(ret, solve(x + K - 2 * i) + 1);
    }

    return ret;
}



signed main() {
    ios::sync_with_stdio(0); cin.tie(0);


    cin >> n >> K;
    string s; cin >> s;

    int h = count(all(s), 'H');


    memset(dp, -1, sizeof(dp));

    int res = solve(h);

    if (res == inf) {
        res = -1;
    }


    cout << res << '\n';






    return 0;
}