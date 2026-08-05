#include<bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;
const int N = 15e6, mod = 1e9+7;

bitset<N+5> flag;

int pw(int a, int n) {
    if (n==1) return a;
    int t=pw(a, n/2);
    if (n&1) return t*t%mod*a%mod;
    return t*t%mod;
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n,m; cin>>n>>m;
    if (n>m) swap(n,m);
    int cnt = 0;
    for (int j=2; j<=n; j*=2) cnt+=(n/j)*(m/j);
    for (int j=4; j<=n; j+=2) flag[j] = true;
    int res = cnt ? pw(2,cnt) : 1;
    for (int i=3; i<=n; i+=2) {
        if (flag[i]) continue;
        cnt = 0;
        for (int j=i; j<=n; j*=i) cnt+=(n/j)*(m/j);
        res = res*pw(i,cnt)%mod;
        for (int j=i*i; j<=n; j+=i*2) flag[j] = true;
    }
    cout << res << '\n';
    return 0;
}