#include <bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;
const int inf = 1LL<<31;

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int k,n; cin>>k>>n;
    int prime[105];
    set<int> s;
    for (int i=1; i<=k; i++) {
        cin>>prime[i];
        s.insert(prime[i]);
    }
    int res = 0;
    while (n--) {
        if (res == *s.begin()) s.erase(s.begin());
        res = *s.begin(); s.erase(s.begin());
        for (int i=1; i<=k; i++) {
            if (res*prime[i] >= inf) break;
            s.insert(res*prime[i]);
        }
    }
    cout << res << '\n';
    return 0;
}