#include <bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int le,ri; cin>>le>>ri;
    int res = ri-le+1;
    for (int i=le; i<=ri; i++) {
        int cur = i;
        for (int j=2; j<=sqrt(cur); j++) {
            int cnt = 0;
            while (cur % j == 0) {
                cur /= j;
                cnt++;
            }
            if (cnt >= 2) {
                res--;
                break;
            }
        }
    }
    cout << res << '\n';
    return 0;
}