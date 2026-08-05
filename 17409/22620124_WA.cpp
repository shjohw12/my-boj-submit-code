#include <bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;
const int mod = 1e9+7;

int n, tree[11][200200];

int solve(int le, int ri, int *T) {
    int ret = 0;
    for (le+=n, ri+=n; le<=ri; le/=2, ri/=2) {
        if (le&1) ret += T[le++];
        if (~ri&1) ret += T[ri--];
    }
    return ret;
}

void update(int idx, int val, int *T) {
    for (idx+=n; idx>0; idx/=2) {
        T[idx] += val;
    }
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int k; cin>>n>>k;
    for (int i=1; i<=n; i++) {
        int a; cin>>a;
        a--;
        update(a, 1, tree[1]);
        for (int i=1; i<k; i++) {
            int r = solve(0, a-1, tree[i]);
            update(a, r, tree[i+1]);
        }
    }
    int res = 0;
    for (int i=0; i<n; i++) res = (res + tree[k][n+i]) % mod;
    cout << res << '\n';
    return 0;
}