#include<bits/stdc++.h>
#define int long long
#define zmrl(x) signed((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define mt make_tuple
#define fi first
#define se second
using namespace std;
using pi = pair<int,int>;

const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;



signed main() {
    ios_base::sync_with_stdio(0); cin.tie(0);
    int n, D; cin>>n>>D;
    int A[100100];
    int dp[100100];
    dp[0] = 0;
    for (int i=1; i<=n; i++) cin>>A[i];
    deque<int> dq;
    dq.pb(0);
    int res = minf;
    for (int i=1; i<=n; i++) {
        while (dq.front() < i-D) dq.pop_front();
        dp[i] = A[i] + max(0LL, dp[dq.front()]);
        res = max(res, dp[i]);
        while (zmrl(dq) && dp[dq.back()] < dp[i]) dq.pop_back();
        dq.pb(i);
    }
    cout<<res<<'\n';
    return 0;
}