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

int n,m;
int target[300300];
vector<int> v[300300];
ti meteor[300300];
int le[300300];
int ri[300300];
int res[300300];
int tree[300300];

int sumq(int idx) {
    int ret = 0;
    for (; idx; idx^=idx&-idx) {
        ret += tree[idx];
    }
    return ret;
}

void update(int idx, int val) {
    for (; idx<=m; idx+=idx&-idx) {
        tree[idx] += val;
    }
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);


    cin>>n>>m;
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
                if (r < m) update(r+1, -a);
                update(l, a);
            }
            else {
                update(l, a);
                update(r+1, -a);
                update(1, a);
            }


            for (auto &me : u[i]) {
                int ret = 0;
                for (auto &mine : v[me]) {
                    ret += sumq(mine);
                    if (ret >= target[me]) break;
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