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
    int TC; cin>>TC;
    for (int tc=1; tc<=TC; tc++) {
        int n; cin>>n;
        bool flag = false;
        for (int i=2; i*i/2<=n && !flag; i++) {
            if (i&1) {
                if (n%i == 0 && n/i > i/2) {
                    flag = true;
                    cout << n << " = ";
                    for (int j=n/i-i/2; j<=n/i+i/2; j++) {
                        cout << j;
                        if (j<n/i+i/2) cout << " + ";
                    }
                    cout << '\n';
                }
            }
            else {
                if (n%(i/2) == 0 && (2*n/i)&1 && n/i >= i/2) {
                    flag = true;
                    cout << n << " = ";
                    for (int j=n/i-i/2+1; j<=n/i+i/2; j++) {
                        cout << j;
                        if (j<n/i+i/2) cout << " + ";
                    }
                    cout << '\n';
                }
            }
        }
        if (flag) continue;
        cout << "IMPOSSIBLE\n";
    }
    return 0;
}