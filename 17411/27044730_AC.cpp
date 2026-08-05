#include<bits/stdc++.h>
#define int long long
#define double long double
#define sz(x) (int)(x).size()
#define all(x) (x).begin(),(x).end()
#define pb push_back
#define x first
#define y second
using namespace std;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;
const int mod = 1e9+7;

int n;
int A[1001001];
int dp[1001001];
vector<pi> dp2[1001001];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    cin>>n;
    vector<int> v(n);
    for (int i=1; i<=n; i++) {
        cin>>A[i];
        v[i-1] = A[i];
    }
    sort(all(v));
    v.erase(unique(all(v)), v.end());
    for (int i=1; i<=n; i++) {
        A[i] = lower_bound(all(v), A[i]) - v.begin();
    }
    v.clear();
    for (int i=1; i<=n; i++) {
        auto it = lower_bound(all(v), A[i]);
        dp[i] = it - v.begin() + 1;
        if (it == v.end()) v.pb(A[i]);
        else *it = A[i];
    }
    int lis = sz(v);
    int res = 0;
    for (int i=1; i<=n; i++) {
        if (dp[i]==1) {
            if (!sz(dp2[1])) dp2[1].pb(pi(A[i], 1));
            else dp2[1].pb(pi(A[i], dp2[1].back().y+1));
            if (lis == 1) {
                res++;
                if (res>=mod) res-=mod;
            }
        }
        else {
            vector<pi> &u = dp2[dp[i]-1];
            auto it = upper_bound(all(u), pi(A[i], 0), greater<pi>());
            int a = u.back().y - (it==u.begin() ? 0 : prev(it)->y) + mod;
            a%=mod;
            if (!sz(dp2[dp[i]])) dp2[dp[i]].pb(pi(A[i], a));
            else dp2[dp[i]].pb(pi(A[i], (dp2[dp[i]].back().y + a)%mod));
            if (lis == dp[i]) {
                res+=a;
                if (res>=mod) res-=mod;
            }
        }
    }
    cout<<lis<<' '<<res<<'\n';
    return 0;
}