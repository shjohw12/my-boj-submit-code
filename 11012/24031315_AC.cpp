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
const int N = 1e5+1;

struct node {
    int le, ri, val;
};

int root[100100];
vector<node> Node;

void init(int nidx, int st, int en) {
    if (st==en) return;
    Node.pb({0,0,0});
    Node[nidx].le=zmrl(Node)-1;
    init(Node[nidx].le, st, st+en>>1);
    Node.pb({0,0,0});
    Node[nidx].ri=zmrl(Node)-1;
    init(Node[nidx].ri, (st+en>>1)+1, en);
}

void update(int nidx, int st, int en, int uidx) {
    if (st==en) return;
    int mid=st+en>>1;
    if (uidx<=mid) {
        int lidx=Node[nidx].le;
        Node.pb({Node[lidx].le, Node[lidx].ri, Node[lidx].val+1});
        update(Node[nidx].le=zmrl(Node)-1, st, mid, uidx);
    }
    else {
        int ridx=Node[nidx].ri;
        Node.pb({Node[ridx].le, Node[ridx].ri, Node[ridx].val+1});
        update(Node[nidx].ri=zmrl(Node)-1, mid+1, en, uidx);
    }
}

int solve(int nidx, int st, int en, int le, int ri) {
    if (ri < st || le > en) return 0;
    if (le <= st && en <= ri) return Node[nidx].val;
    return solve(Node[nidx].le, st, st+en>>1, le, ri)+solve(Node[nidx].ri, (st+en>>1)+1, en, le, ri);
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int TC; cin>>TC;
    for (int tc=1; tc<=TC; tc++) {
        Node.clear();
        vector<int> xidx[N+5];
        int n,m; cin>>n>>m;
        for (int i=1; i<=n; i++) {
            int x,y; cin>>x>>y;
            ++x; ++y;
            xidx[y].pb(x);
        }
        Node.pb({0,0,0});
        init(0, 1, N);
        for (int i=1; i<=N; i++) {
            Node.pb({Node[root[i-1]].le, Node[root[i-1]].ri, Node[root[i-1]].val});
            root[i] = zmrl(Node)-1;
            for (auto &x : xidx[i]) {
                Node[root[i]].val+=1;
                update(root[i], 1, N, x);
            }
        }
        int res=0;
        while (m--) {
            int l,r,b,t; cin>>l>>r>>b>>t;
            ++l;++r;++b;++t;
            res+=solve(root[t], 1, N, l, r)-solve(root[b-1], 1, N, l, r);
        }
        cout<<res<<'\n';
    }
    return 0;
}