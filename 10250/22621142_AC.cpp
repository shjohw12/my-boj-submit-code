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
        int h,w,n; cin>>h>>w>>n;
        cout << (n%h == 0 ? h : n%h);
        int a = n/h + (n%h ? 1 : 0);
        if (a < 10) cout << 0;
        cout << a << '\n';
    }
    return 0;
}