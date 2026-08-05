#include<bits/stdc++.h>
#define int ll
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

int A[105];
bitset<200200> dp;

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int TC; cin>>TC;
    int n,E;
    for (int tc=1; tc<=TC; tc++) {
        cin>>n>>E;
        for (int i=1; i<=n; i++) cin>>A[i];
        if (accumulate(A+1, A+n+1, 0LL)*2 < E) {
            cout<<"FULL"<<'\n';
            continue;
        }
        dp.reset();
        dp[0] = 1;
        for (int i=1; i<=n; i++) {
            dp = dp | (dp<<A[i]);
        }
        E = (E+1)/2;
        for (;; E++) {
            if (dp[E]) break;
        }
        cout<<E<<'\n';
    }
    return 0;
}