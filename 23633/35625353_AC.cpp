#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

#ifdef LOCAL
void debug_out() { cerr << endl; }
template<typename Head, typename... Tail>
void debug_out(Head H, Tail... T) { cerr << " " << H, debug_out(T...); }
#define debug(...) cerr << #__VA_ARGS__ << " =", debug_out(__VA_ARGS__)
#else
#define debug(...) 0xF
#endif




int a, b;
bool not_prime[2020];
int dp[2020][2020][2];

int solve(int i, int j, int k) {
    if (j == b) {
        if (i > 0) {
            return not_prime[j] ? 0 : 1;
        }
        return not_prime[j] ? 0 : -1;
    }

    int &ret = dp[i][j][k];
    if (~ret) {
        return ret;
    }

    if (k == 1) {
        ret = solve(i - 1, j + 1, 0) + (not_prime[j] ? 0 : 1);
    }
    else {
        if (i == 0) {
            ret = -solve(a, j, 1);
        }
        else {
            ret = max(solve(i - 1, j + 1, 0) + (not_prime[j] ? 0 : 1), -solve(a, j, 1));
        }
    }

    debug(i, j, k, ret);

    return ret;
}




signed main() {
#ifdef LOCAL
    freopen("debug", "w", stderr);
#endif
    ios::sync_with_stdio(0);
    cin.tie(0);

    not_prime[1] = true;


    for (int i = 2; i <= 2000; i++) {
        for (int j = 2; j * j <= i; j++) {
            if (i % j == 0) {
                not_prime[i] = true;
                break;
            }
        }
        // if (i >= 10 && i <= 30) {
            // debug(i, not_prime[i]);
        // }
    }



    int TC; cin >> TC;
    while (TC--) {
        cin >> a >> b;
        memset(dp, -1, sizeof(dp));

        int ret = solve(a, 1, 1);

        if (ret > 0) {
            cout << "kuro" << '\n';
        }
        else if (ret == 0) {
            cout << "draw" << '\n';
        }
        else {
            cout << "siro" << '\n';
        }
    }










    return 0;
}