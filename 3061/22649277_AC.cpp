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
        int n; cin>>n;
        int idx[1005], getidx[1005], target[1005];
        for (int i=1; i<=n; i++) {
            int a; cin>>a;
            target[a] = idx[i] = getidx[i] = i;
        }
        int res = 0;
        for (int i=1; i<=n; i++) {
            int prev = target[i];
            int pos = getidx[prev];
            res += pos-i;
            getidx[prev] = i;
            for (int j=i; j<pos; j++) {
                int cur = idx[j];
                getidx[cur]++;
                idx[j] = prev;
                prev = cur;
            }
            idx[pos] = prev;
        }
        cout << res << '\n';
    }
    return 0;
}