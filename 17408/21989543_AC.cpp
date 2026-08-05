#include <bits/stdc++.h>
#define int long long
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair <int, int>;

pii tree[200200];

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n; cin>>n;
    for (int i=1; i<=n; i++) {
        int a; cin>>a;
        tree[n+i-1] = {a, 0};
    }
    for (int i=n-1; i>0; i--) {
        int tmp[4] = {tree[i*2].fi, tree[i*2].se, tree[i*2+1].fi, tree[i*2+1].se};
        sort(tmp, tmp+4, greater<int>());
        tree[i] = {tmp[0], tmp[1]};
    }
    int m; cin>>m;
    while (m--) {
        int type, a, b; cin>>type>>a>>b;
        if (type == 1) {
            int idx = n+a-1;
            tree[idx] = {b, 0};
            idx/=2;
            for (; idx>0; idx/=2) {
                int tmp[4] = {tree[idx*2].fi, tree[idx*2].se, tree[idx*2+1].fi, tree[idx*2+1].se};
                sort(tmp, tmp+4, greater<int>());
                tree[idx] = {tmp[0], tmp[1]};
            }
            continue;
        }
        int r1 = 0, r2 = 0;
        for (int le=n+a-1, ri=n+b-1; le<=ri; le/=2, ri/=2) {
            if (le&1) {
                int tmp[4] = {tree[le].fi, tree[le].se, r1, r2};
                sort(tmp, tmp+4, greater<int>());
                r1 = tmp[0], r2 = tmp[1];
                le++;
            }
            if (!(ri&1)) {
                int tmp[4] = {tree[ri].fi, tree[ri].se, r1, r2};
                sort(tmp, tmp+4, greater<int>());
                r1 = tmp[0], r2 = tmp[1];
                ri--;
            }
        }
        cout << r1 + r2 << '\n';
    }
    return 0;
}