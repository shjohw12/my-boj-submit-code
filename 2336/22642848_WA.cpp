#include <bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;

int n, getidx[500500], getidx2[500500], tree[1000100], tree2[1000100];

void update(int idx, int *T) {
    for (idx+=n; idx; idx>>=1) T[idx] += 1;
}

int solve(int le, int ri, int *T) {
    int ret = 0;
    for (le+=n, ri+=n; le<=ri; le>>=1, ri>>=1) {
        if (le&1) ret += tree[le++];
        if (~ri&1) ret += tree[ri--];
    }
    return ret;
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    cin>>n;
    for (int i=0; i<n; i++) {
        int a; cin>>a;
        getidx[a] = i;
    }
    for (int i=0; i<n; i++) {
        int a; cin>>a;
        getidx2[a] = i;
    }
    int res = 0;
    for (int i=0; i<n; i++) {
        int a; cin>>a;
        if (!solve(0, getidx[a]-1, tree) || !solve(0, getidx2[a]-1, tree2)) res++;
        update(getidx[a], tree);
        update(getidx2[a], tree2);
    }
    cout << res << '\n';
    return 0;
}