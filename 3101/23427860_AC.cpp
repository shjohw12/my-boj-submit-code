#include<bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n,k; cin>>n>>k;
    char buf[300300]; cin>>(buf+1);
    int r=1, c=1, res=1;
    for (int i=1; i<=k; i++) {
        if (buf[i]=='U') r--;
        else if (buf[i]=='D') r++;
        else if (buf[i]=='L') c--;
        else c++;

        int a = r+c-1;

        if (a <= n) {
            int b = a*(a+1)/2;
            if (a&1) {
                res += b - r + 1;
            }
            else {
                res += b - a + r;
            }
        }
        else {
            int b = n*n - (2*n-1-a)*(2*n-a)/2;
            if (a&1) {
                res += b - n + c;
            }
            else {
                res += b - n + r;
            }
        }
    }
    cout << res << '\n';
    return 0;
}