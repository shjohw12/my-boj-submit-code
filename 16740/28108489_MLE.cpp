#include<bits/stdc++.h>
// #define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
#define pb push_back
#define x first
#define y second
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

int A[5050];
unordered_map<int,short> dp[5050];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n; cin>>n;
    for (int i=1; i<=n; i++) cin>>A[i];
    sort(A+1, A+n+1);

    int res = 2;
    dp[n-1][A[n] - A[n-1]] = 2;

    for (int i=n-2; i; i--) {
        for (int j=i+1; j<=n; j++) {
            int d = A[j] - A[i];
            auto it = dp[j].find(d);
            if (it != dp[j].end()) {
                res = max(res, int(dp[i][d] = it->y + 1));
                dp[j].erase(it);
            }
            else {
                dp[i][d] = 2;
            }
        }
    }
    cout<<res<<'\n';

    return 0;
}