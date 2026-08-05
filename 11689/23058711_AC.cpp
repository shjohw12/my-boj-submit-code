#include <bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;
const int N = 1e6;

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n; cin>>n;
    int nn = n;
    vector<int> prime;
    if (nn % 2 == 0) {
        while (nn % 2 == 0) nn>>=1;
        prime.pb(2);
    }
    for (int i=3; i*i<=nn; i+=2) {
        if (nn % i == 0) {
            while (nn % i == 0) nn/=i;
            prime.pb(i);
        }
    }
    if (nn > 1) prime.pb(nn);
    int res = n;
    int sz = zmrl(prime);
    for (int i=1; i<(1<<sz); i++) {
        int cur = 1, cnt = 0;
        for (int j=0; j<sz; j++) {
            if (i & (1<<j)) {
                cur *= prime[j];
                cnt++;
            }
        }
        if (cnt & 1) res -= n/cur;
        else res += n/cur;
    }
    cout << res << '\n';
    return 0;
}