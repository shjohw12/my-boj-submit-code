#include <bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;
const int inf = 1e9;

vector<int> zip;
int A[100100];

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n,b; cin>>n>>b>>b;
    int A[100100], psum[100100], rpsum[100100];
    for (int i=0; i<n; i++) cin>>A[i];
    psum[0] = A[0];
    for (int i=1; i<n; i++) psum[i] = psum[i-1] + A[i];
    rpsum[n-1] = inf - A[n-1];
    for (int i=n-2; i>=0; i--) rpsum[i] = rpsum[i+1] + inf - A[i];
    int lp=0, rp=0;
    int res = 1;
    while (lp <= rp && rp < n) {
        int mp = (lp+rp)/2;
        int curb = psum[rp] - psum[mp] - (rp-mp)*A[mp] + rpsum[lp] - rpsum[mp] - (mp-lp)*(inf-A[mp]);
        if (curb <= b) {
            res = max(res, rp-lp+1);
            rp++;
        }
        else lp++;
    }
    cout << res << '\n';
    return 0;
}