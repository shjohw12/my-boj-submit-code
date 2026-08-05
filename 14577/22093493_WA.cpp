#include <bits/stdc++.h>
#define int long long
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;
using pp = pair<int, pii>;

int sz, A[100100], cur[100100], tree[400400];
pii range[400400];
vector <int> idx;

int getidx(int x) {
    return lower_bound(idx.begin(), idx.end(), x) - idx.begin();
}

int ridx(int x) {
    return (upper_bound(idx.begin(), idx.end(), x) - idx.begin()) - 1;
}

int solve(int le, int ri) {
    int ret = 0;
    for (le+=sz, ri+=sz; le<=ri; le/=2, ri/=2) {
        if (le&1) ret += tree[le++];
        if (!(ri&1)) ret += tree[ri--];
    }
    return ret;
}

void update(int i, int val) {
    for (i+=sz; i>0; i/=2) {
        tree[i] += val;
    }
}

int order(int node, int val) {
    if (node >= sz) return idx[node-sz];
    if (range[node*2].se < range[node*2+1].fi) {
        if (tree[node*2+1] >= val) return order(node*2+1, val);
        return order(node*2, val - tree[node*2+1]);
    }
    if (tree[node*2] >= val) return order(node*2, val);
    return order(node*2+1, val - tree[node*2]);
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n,m; cin>>n>>m;
    for (int i=1; i<=n; i++) {
        cin>>A[i];
        idx.pb(cur[i]=A[i]);
    }
    vector <pp> query;
    while (m--) {
        int a,b; cin>>a>>b;
        if (a==1) {
            int c; cin>>c;
            idx.pb({A[b]+=c});
            query.pb({a, {b,c}});
        }
        else if (a==2) {
            int c; cin>>c;
            idx.pb({A[b]-=c});
            query.pb({a, {b,c}});
        }
        else if (a==3) {
            int c; cin>>c;
            query.pb({a, {b,c}});
        }
        else query.pb({a, {b,0}});
    }
    sort(idx.begin(), idx.end());
    idx.erase(unique(idx.begin(), idx.end()), idx.end());
    sz = idx.size();
    for (int i=1; i<=n; i++) {
        tree[getidx(cur[i])+sz]++;
    }
    for (int i=sz; i<sz*2; i++) {
        range[i] = {i-sz, i-sz};
    }
    for (int i=sz-1; i>0; i--) {
        tree[i] = tree[i*2] + tree[i*2+1];
        range[i] = {min(range[i*2].fi, range[i*2+1].fi), max(range[i*2].se, range[i*2+1].se)};
    }
    for (const auto &q : query) {
        if (q.fi == 1) {
            update(getidx(cur[q.se.fi]), -1);
            update(getidx(cur[q.se.fi]+=q.se.se), 1);
        }
        else if (q.fi == 2) {
            update(getidx(cur[q.se.fi]), -1);
            update(getidx(cur[q.se.fi]-=q.se.se), 1);
        }
        else if (q.fi == 3) {
            cout << solve(getidx(q.se.fi), ridx(q.se.se)) << '\n';
        }
        else {
            cout << order(1, q.se.fi) << '\n';
        }
    }
    return 0;
}