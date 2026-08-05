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
        int m,n,x,y; cin>>m>>n>>x>>y;
        bool flag = false;
        for (int i=0; i<=m; i++) {
            int cur = i*m + x;
            if (cur % n == y) {
                flag = true;
                cout << cur << '\n';
                break;
            }
        }
        if (!flag) cout << -1 << '\n';
    }
    return 0;
}