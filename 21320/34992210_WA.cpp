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

int dp[3030];

void add(int &a, int b) {
    a += b;
    if (a >= mod) {
        a -= mod;
    }
    else if (a < 0) {
        a += mod;
    }
}


signed main() {
    ios::sync_with_stdio(0); cin.tie(0);


    int n, K; cin >> n >> K;

    if (n == 1) {
        cout << 0 << '\n';
        return 0;
    }

    if (n == 2) {
        cout << (K == 1) << '\n';
        return 0;
    }


    for (int i = 3; i <= n; i++) {
        dp[i] = i - 2;
        for (int j = 1; j <= i - 2; j++) {
            add(dp[i], dp[j]);
        }
        add(dp[i], dp[i]);
    }

    int res = dp[n];
    add(res, K < n - 2 || K == n - 1);


    cout << res << '\n';


    return 0;
}