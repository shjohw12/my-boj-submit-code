#pragma GCC optimize("Ofast")
#pragma GCC target("sse,sse2,sse3,ssse3,sse4,popcnt,abm,mmx,avx,tune=native")
#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
#define x first
#define y second
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;
using ti = tuple<int,int,int>;

struct node {
    int val,lazy;
};

int target[300300];
vector<int> v[300300];
ti meteor[300300];
int le[300300];
int ri[300300];
int res[300300];
node tree[300300<<2];

void prop(int nidx, int st, int en) {
    if (!tree[nidx].lazy) return;
    tree[nidx].val += (en-st+1)*tree[nidx].lazy;
    if (st != en) {
        tree[nidx<<1].lazy += tree[nidx].lazy;
        tree[nidx<<1|1].lazy += tree[nidx].lazy;
    }
    tree[nidx].lazy = 0;
}

void update(int nidx, int st, int en, int le, int ri, int val) {
    prop(nidx, st, en);
    if (st > ri || en < le || le > ri) return;
    if (le <= st && en <= ri) {
        tree[nidx].val += (en-st+1)*val;
        if (st != en) {
            tree[nidx<<1].lazy += val;
            tree[nidx<<1|1].lazy += val;
        }
        return;
    }
    update(nidx<<1, st, st+en>>1, le, ri, val);
    update(nidx<<1|1, (st+en>>1)+1, en, le, ri, val);
    tree[nidx].val = tree[nidx<<1].val + tree[nidx<<1|1].val;
}

int sumq(int nidx, int st, int en, int le, int ri) {
    prop(nidx, st, en);
    if (st > ri || en < le || le > ri) return 0;
    if (le <= st && en <= ri) return tree[nidx].val;
    return sumq(nidx<<1, st, st+en>>1, le, ri) + sumq(nidx<<1|1, (st+en>>1)+1, en, le, ri);
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);


    int n,m; cin>>n>>m;
    for (int i=1; i<=m; i++) {
        int a; cin>>a;
        v[a].push_back(i);
    }
    for (int i=1; i<=n; i++) {
        cin>>target[i];
    }

    int q; cin>>q;
    for (int i=1; i<=q; i++) {
        int l,r,a; cin>>l>>r>>a;
        meteor[i] = ti(l,r,a);
    }

    fill(le+1, le+n+1, 1);
    fill(ri+1, ri+n+1, q);

    while (1) {
        vector<int> u[300300];

        bool fin = 1;
        for (int i=1; i<=n; i++) {
            if (le[i] <= ri[i]) {
                fin = 0;
                int mid = le[i]+ri[i]>>1;
                u[mid].push_back(i);
            }
        }
        if (fin) break;

        memset(tree, 0, sizeof tree);

        for (int i=1; i<=q; i++) {
            auto [l,r,a] = meteor[i];

            if (l <= r) {
                update(1, 1, m, l, r, a);
            }
            else {
                update(1, 1, m, l, m, a);
                update(1, 1, m, 1, r, a);
            }


            for (auto &me : u[i]) {
                int ret = 0;
                for (auto &mine : v[me]) {
                    if ((ret += sumq(1, 1, m, mine, mine)) >= target[me]) break;
                }
                if (ret >= target[me]) {
                    res[me] = i;
                    ri[me] = i-1;
                }
                else {
                    le[me] = i+1;
                }
            }
        }
    }


    for (int i=1; i<=n; i++) {
        if (!res[i]) cout<<"NIE"<<'\n';
        else cout<<res[i]<<'\n';
    }
    return 0;
}