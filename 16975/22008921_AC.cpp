#include <bits/stdc++.h>
#define int long long
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair <int, int>;

int n, A[100100], tree[100100];

int solve(int i) {
    int ret = 0;
    for (; i>0; i-=(i&-i)) {
        ret += tree[i];
    }
    return ret;
}

void update(int i, int val) {
    for (; i<=n; i+=(i&-i)) {
        tree[i] += val;
    }
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    cin>>n;
    for (int i=1; i<=n; i++) cin>>A[i];
    for (int i=1; i<=n; i++) {
        update(i, A[i]-A[i-1]);
    }
    int m; cin>>m;
    while (m--) {
        int type; cin>>type;
        if (type == 1) {
            int le, ri, k; cin>>le>>ri>>k;
            update(le, k);
            if (ri < n) update(ri+1, -k);
            continue;
        }
        int x; cin>>x;
        cout << solve(x) << '\n';
    }
    return 0;
}