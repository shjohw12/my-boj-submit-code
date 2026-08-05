#include <bits/stdc++.h>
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
    int TC; cin>>TC;
    for (int tc=1; tc<=TC; tc++) {
        int n,m; cin>>n>>m;
        cout << 1 << '\n';
        if (~n&1) {
            for (int i=0; i<n; i++) {
                for (int j=0; j<m; j++) {
                    int jj = (i&1) ? m-1-j : j;
                    cout << '(' << i << ',' << jj << ')' << '\n';
                }
            }
        }
        else if (~m&1) {
            for (int j=0; j<m; j++) {
                for (int i=0; i<n; i++) {
                    int ii = (j&1) ? n-1-i : i;
                    cout << '(' << ii << ',' << j << ')' << '\n';
                }
            }
        }
        else {
            for (int j=0; j<m; j++) {
                for (int i=0; i<2; i++) {
                    int ii = (j&1) ? 1-i : i;
                    cout << '(' << ii << ',' << j << ')' << '\n';
                }
            }
            for (int j=m-1; j>=0; j--) {
                for (int i=2; i<n; i++) {
                    int ii = (j&1) ? n+1-i : i;
                    cout << '(' << ii << ',' << j << ')' << '\n';
                }
            }
        }
    }
    return 0;
}