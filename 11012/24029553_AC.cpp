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
    int val=0;
    node* lp=nullptr, *rp=nullptr;

    node* insert(int le, int ri, int idx) {
        if (le > idx || ri < idx) return this;
        if (le==ri) {
            node* leaf = new node;
            leaf->val = this->val+1;
            return leaf;
        }
        node* ll = this->lp->insert(le, le+ri>>1, idx);
        node* rr = this->rp->insert((le+ri>>1)+1, ri, idx);
        node* leaf = new node;
        leaf->lp=ll; leaf->rp=rr;
        leaf->val = ll->val+rr->val;
        return leaf;
    }
};

int solve(int st, int en, int le, int ri, node* cur) {
    if (ri < st || le > en) return 0;
    if (le <= st && en <= ri) return cur->val;
    return solve(st, st+en>>1, le, ri, cur->lp)+solve((st+en>>1)+1, en, le, ri, cur->rp);
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int TC; cin>>TC;
    for (int tc=1; tc<=TC; tc++) {
        int n,m; cin>>n>>m;
        vector<int> xidx[N+5];
        for (int i=1; i<=n; i++) {
            int x,y; cin>>x>>y;
            ++x; ++y;
            xidx[y].pb(x);
        }
        vector<node*> tree(N+5);
        tree[0] = new node;
        tree[0]->lp=tree[0]->rp=tree[0];
        for (int i=1; i<=N; i++) {
            tree[i]=tree[i-1];
            for (auto &x: xidx[i]) {
                tree[i] = tree[i]->insert(1, N, x);
            }
        }
        int res=0;
        while (m--) {
            int l,r,b,t; cin>>l>>r>>b>>t;
            ++l; ++r; ++b; ++t;
            res+=solve(1,N,l,r,tree[t])-solve(1,N,l,r,tree[b-1]);
        }
        cout<<res<<'\n';
    }
    return 0;
}