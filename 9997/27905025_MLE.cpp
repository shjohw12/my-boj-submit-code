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

int A[25];
int dp[1<<25];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n; cin>>n;
    for (int i=0; i<n; i++) {
        string s; cin>>s;
        int bit = 0;
        for (auto &j : s) {
            bit |= 1<<(j-'a');
        }
        A[i] = bit;
    }
    int res = 0;
    for (int msk=1; msk<1<<n; msk++) {
        dp[msk] = dp[msk ^ (1<<__builtin_ctz(msk))] | A[__builtin_ctz(msk)];
        if (__builtin_popcount(dp[msk]) == 26) ++res;
    }
    cout<<res<<'\n';
    return 0;
}