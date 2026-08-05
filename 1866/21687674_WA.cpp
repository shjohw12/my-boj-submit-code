#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 1e6+5;

int A[10005], sum[3005][3005];
ll dp[3005][3005];
vector <pii> v;
int main() {
    int n; scanf("%d", &n);
    while (n--) {
        int a; scanf("%d", &a);
        A[a]++;
    }
    ll tr, hl; scanf("%lld%lld", &tr, &hl);
    v.pb({0, 0});
    for (int i=1; i<=10000; i++) {
        if (A[i]) v.pb({i, A[i]});
    }
    n = v.size()-1;
    for (int i=2; i<=n; i++) {
        for (int j=i-1; j>=1; j--) {
            sum[i][j] = sum[i][j+1] + (v[i].fi-v[j].fi)*v[j].se*tr;
        }
    }
    for (int i=1; i<=n; i++) {
        dp[0][i] = dp[0][i-1] + v[i].fi*v[i].se*tr;
    }
    ll res = dp[0][n];
    for (int i=1; i<=n; i++) {
        dp[i][i] = sum[i][1];
        for (int j=1; j<i; j++) {
            int mid = (v[i].fi+v[j].fi)/2;
            int idx = upper_bound(v.begin(), v.end(), make_pair(mid, 3005)) - v.begin();
            dp[i][i] = min(dp[i][i], sum[i][idx] + dp[j][idx-1]);
        }
        dp[i][i] += hl;
        for (int j=i+1; j<=n; j++) {
            dp[i][j] = dp[i][j-1] + (v[j].fi-v[i].fi)*v[j].se*tr;
        }
        res = min(res, dp[i][n]);
    }
    printf("%lld\n", res);
    return 0;
}