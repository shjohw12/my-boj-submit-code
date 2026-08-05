#include <bits/stdc++.h>
#define int long long
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair <int, int>;
const int N = 1e6+5;

int n, A[N], tree[N];

int solve(int i) {
    int ret = 0;
    while (i > 0) {
        ret += tree[i];
        i -= (i & -i);
    }
    return ret;
}

void update(int i, int val) {
    while (i <= n) {
        tree[i] += val;
        i += (i & -i);
    }
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int m,k; cin>>n>>m>>k;
    for (int i=1; i<=n; i++) {
        cin>>A[i];
        update(i, A[i]);
    }
    m+=k;
    while (m--) {
        int a,b,c; cin>>a>>b>>c;
        if (a==1) {
            update(b, c-A[b]);
            A[b] = c;
            continue;
        }
        cout << solve(c)-solve(b-1) << '\n';
    }
    return 0;
}