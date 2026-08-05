#include<bits/stdc++.h>
#define int long long
#define zmrl(x) signed((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define fi first
#define se second
using namespace std;
using pii = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n; cin>>n;
    int A[50050];
    for (int i=1; i<=n; i++) cin>>A[i];
    int sum = accumulate(A+1, A+n+1, 0LL);
    int psum[50050]; psum[0] = 0;
    for (int i=1; i<=n; i++) psum[i] = psum[i-1] + A[i];
    int res = 0;
    for (int i=1; i<=n; i++) {
        int idx = lower_bound(psum+i, psum+n+1, psum[i-1]+sum/2) - psum;
        for (int j=idx-1; j<=idx+1&&j<=n; j++) {
            res = max(res, min(psum[j]-psum[i-1], sum-psum[j]+psum[i-1]));
        }
    }
    cout<<res<<'\n';
    return 0;
}