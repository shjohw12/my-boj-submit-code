#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;







signed main() {
    ios::sync_with_stdio(0); cin.tie(0);



    int n, mod; cin >> n >> mod;

    int res = 0;


    for (int i = 2; i * i <= n; i++) {
        if (n % i == 0) {
            res += i;
            if (i * i != n) {
                res += n / i;
            }
        }
    }


    cout << res * (n - 2) % mod << '\n';





    return 0;
}