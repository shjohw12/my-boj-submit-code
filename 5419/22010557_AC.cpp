#include <bits/stdc++.h>
#define int long long
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair <int, int>;

int nn, tree[200200];
pii A[100100];
vector <int> idx;

int getidx(int x) {
    return lower_bound(idx.begin(), idx.end(), x) - idx.begin();
}

void update(int i) {
    for (i+=nn; i>0; i/=2) tree[i] -= 1;
}

int solve(int le, int ri) {
    int ret = 0;
    for (le+=nn, ri+=nn; le<=ri; le/=2, ri/=2) {
        if (le&1) ret += tree[le++];
        if (!(ri&1)) ret += tree[ri--];
    }
    return ret;
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int TC; cin >> TC;
    for (int tc=1; tc<=TC; tc++) {
        idx.clear();
        int n; cin>>n;
        for (int i=0; i<n; i++) {
            int a,b; cin>>a>>b;
            idx.pb(b);
            A[i] = {a, b};
        }
        sort(idx.begin(), idx.end());
        idx.erase(unique(idx.begin(), idx.end()), idx.end());
        nn = idx.size();
        for (int i=nn; i<2*nn; i++) tree[i] = 0;
        for (int i=0; i<n; i++) {
            tree[nn+getidx(A[i].se)]++;
        }
        for (int i=nn-1; i>0; i--) tree[i] = tree[i*2] + tree[i*2+1];
        sort(A, A+n, [&](const pii &p1, const pii &p2) {
            return p1.fi != p2.fi ? p1.fi < p2.fi : p1.se > p2.se;
        });
        int res = 0;
        for (int i=0; i<n; i++) {
            int cur = getidx(A[i].se);
            res += solve(0, cur) - 1;
            update(cur);
        }
        cout << res << '\n';
    }
    return 0;
}