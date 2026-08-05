#pragma GCC optimize("Ofast,unroll-loops")
#pragma GCC target("sse,sse2,sse3,ssse3,sse4,popcnt,abm,mmx,avx,avx2,fma,tune=native")
#include<bits/stdc++.h>
// #define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

int fib[105];
int dp[3003003];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    fib[0] = fib[1] = 1;
    for (int i=2;; i++) {
        fib[i] = fib[i-1] + fib[i-2];
        if (fib[i] > int(3e6)) {
            break;
        }
    }

    dp[1] = 1;
    for (int i=2; i<=int(3e6); i++) {
        int bit = 0;
        for (int j=1; fib[j] <= i; j++) {
            bit |= (1<<dp[i - fib[j]]);
        }
        for (int j=0;; j++) {
            if (!(bit & (1<<j))) {
                dp[i] = j;
                break;
            }
        }
    }

    int res = 0;
    int n; cin>>n;
    while (n--) {
        int a; cin>>a;
        res ^= dp[a];
    }

    cout<<(res ? "koosaga" : "cubelover")<<'\n';

    return 0;
}