#include <bits/stdc++.h>
#define int long long
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;
using pp = pair<int, pii>;

int sz, A[100100], cur[100100], tree[400400];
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
    for (int i=sz-1; i>0; i--) {
        tree[i] = tree[i*2] + tree[i*2+1];
    }
    for (const auto &q : query) {
        if (q.fi == 1) {
            update(getidx(cur[q.se.fi]), -1);
            update(getidx(cur[q.se.fi]+=q.se.se), 1);
            continue;
        }
        else if (q.fi == 2) {
            update(getidx(cur[q.se.fi]), -1);
            update(getidx(cur[q.se.fi]-=q.se.se), 1);
            continue;
        }
        else if (q.fi == 3) {
            cout << solve(getidx(q.se.fi), ridx(q.se.se)) << '\n';
            continue;
        }
        int le = 0, ri = sz-1, res;
        while (le <= ri) {
            int mid = (le+ri)/2;
            int cnt = solve(mid+1, sz-1);
            if (cnt >= q.se.fi) {
                le = mid+1;
            }
            else {
                ri = mid-1;
                res = mid;
            }
        }
        cout << idx[res] << '\n';
    }
    return 0;
}