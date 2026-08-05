#include <bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;

int gcd(int x, int y) {
    return y ? gcd(y, x%y) : x;
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int TC; cin>>TC;
    for (int tc=1; tc<=TC; tc++) {
        int m,n,x,y; cin>>m>>n>>x>>y;
        int g = gcd(m, n);
        int lim = m*n/g;
        for (int i=0;; i++) {
            int cur = i*m + x;
            if (cur > lim) {
                cout << -1 << '\n';
                break;
            }
            if (cur % n == y || (y == n && cur % n == 0)) {
                cout << cur << '\n';
                break;
            }
        }
    }
    return 0;
}