#include<bits/stdc++.h>
#define int long long
#define zmrl(x) signed((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define fi first
#define se second
using namespace std;
using pii = pair<int,int>;

int tree[1000100<<1];
int L;

void update(int idx) {
    idx+=L+1;
    for (idx>>=1; idx; idx>>=1) {
        tree[idx] = min(tree[idx<<1], tree[idx<<1|1]);
    }
}

int solve(int le, int ri) {
    if (le > L || le > ri) return L;
    ri = min(ri, L);
    int ret = L;
    for (le+=L+1, ri+=L+1; le<=ri; le>>=1, ri>>=1) {
        if (le&1) ret = min(ret, tree[le++]);
        if (~ri&1) ret = min(ret, tree[ri--]);
    }
    return ret;
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n; cin>>n>>L;
    int a,b; cin>>a>>b;
    pii A[1010];
    for (int i=1; i<=n; i++) cin>>A[i].fi>>A[i].se;
    sort(A+1, A+n+1);
    A[n+1] = mp(L+1, L+1);
    vector<pii> v;
    int le = A[1].fi, ri = A[1].se;
    for (int i=2; i<=n+1; i++) {
        if (A[i].fi < ri) {
            ri = max(ri, A[i].se);
        }
        else {
            if (le<ri) v.pb(mp(le,ri));
            le = A[i].fi, ri = A[i].se;
        }
    }
    for (int i=0; i<L; i++) tree[i+L+1] = L;
    tree[L<<1|1] = 0;
    for (int i=L; i; i--) tree[i] = min(tree[i<<1], tree[i<<1|1]);
    int p = zmrl(v)-1;
    for (int i=L-2; i>=0; i-=2) {
        if (i+2*a > L) continue;
        while (p>0 && v[p].fi>=i) p--;
        if (!zmrl(v)) {
            int ret = solve(i+2*a, i+2*b);
            if (ret < L) {
                tree[i+L+1] = ret+1;
                update(i);
            }
            continue;
        }
        if (v[p].fi < i && i < v[p].se) continue;
        if (p == zmrl(v)-1 && v[p].fi<i) {
            int ret = solve(i+2*a, i+2*b);
            if (ret < L) {
                tree[i+L+1] = ret+1;
                update(i);
            }
            continue;
        }
        int l,r;
        if (v[p].fi>=i) l=v[0].fi, r=v[0].se;
        else l=v[p+1].fi, r=v[p+1].se;
        int ret = min(solve(i+2*a, min(l, i+2*b)), solve(r, i+2*b));
        if (ret < L) {
            tree[i+L+1] = ret+1;
            update(i);
        }
    }
    cout<<(tree[L+1] == L ? -1 : tree[L+1])<<'\n';
    return 0;
}