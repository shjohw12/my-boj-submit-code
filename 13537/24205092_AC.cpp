#include<bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define fi first
#define se second
using namespace std;
using pii = pair<int,int>;
using pp = pair<pii, pii>;

struct query {
    int val, type, le, ri;
};

int n;
int tree[100100<<1];

void update(int idx, int val) {
    for (idx+=n-1; idx; idx>>=1) {
        tree[idx]++;
    }
}

int solve(int le, int ri) {
    int ret = 0;
    for (le+=n-1, ri+=n-1; le<=ri; le>>=1, ri>>=1) {
        if (le&1) ret+=tree[le++];
        if (~ri&1) ret+=tree[ri--];
    }
    return ret;
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    cin>>n;
    vector<query> v;
    for (int i=1; i<=n; i++) {
        int a; cin>>a;
        v.pb({a, 0, i, i});
    }
    int m; cin>>m;
    for (int i=1; i<=m; i++) {
        int a,b,c; cin>>a>>b>>c;
        v.pb({c, i, a, b});
    }
    int res[100100];
    sort(ahen(v), [](query &P, query &Q) {
        return P.val != Q.val ? P.val > Q.val : P.type > Q.type;
    });
    for (auto &cur: v) {
        if (cur.type) {
            res[cur.type] = solve(cur.le, cur.ri);
        }
        else {
            update(cur.le, cur.val);
        }
    }
    for (int i=1; i<=m; i++) cout<<res[i]<<'\n';
    return 0;
}