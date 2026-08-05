#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;


const int MAXN = 1001001;

int n, mod;

int POW(int a, int b) {
    int ret = 1;
    for (; b; b >>= 1, a = a * a % mod) {
        if (b & 1) {
            ret = ret * a % mod;
        }
    }
    return ret;
}

void add(int &a, int b) {
    a += b;
    if (a >= mod) {
        a -= mod;
    }
    if (a < 0) {
        a += mod;
    }
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);



    cin >> n >> mod;

    int res = 0;

    for (int i = 2; i * i <= n; i++) {
        if (n % i == 0) {
            add(res, (POW(2, i - 1) - 1) * (n % 2 == 0 && i == n / 2 ? 1 : 2) % mod + mod);
            if (i * i != n) {
                add(res, (POW(2, n / i - 1) - 1) * (n % 2 == 0 && n / i == n / 2 ? 1 : 2) % mod + mod);
            }
        }
    }

    res = res * (n - 2) % mod;

    cout << res << '\n';




    return 0;
}