#include <bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;
const int mod = 5e6;
const int all = 1e5;

int n, tree[51][200200];

int solve(int le, int ri, int *T) {
    int ret = 0;
    for (le+=all, ri+=all; le<=ri; le/=2, ri/=2) {
        if (le&1) ret = (ret + T[le++]) % mod;
        if (~ri&1) ret = (ret + T[ri--]) % mod;
    }
    return ret;
}

void update(int idx, int val, int *T) {
    T[idx+=all] = val;
    for (idx/=2; idx>0; idx/=2) {
        T[idx] = (T[idx*2] + T[idx*2+1]) % mod;
    }
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int k; cin>>n>>k;
    for (int i=1; i<=n; i++) {
        int a; cin>>a;
        a--;
        int tmp[51]; tmp[1] = 1;
        for (int i=1; i<k; i++) {
            tmp[i+1] = solve(0, a-1, tree[i]);
        }
        for (int i=1; i<=k; i++) {
            update(a, tmp[i], tree[i]);
        }
    }
    cout << solve(0, 99999, tree[k]) << '\n';
    return 0;
}