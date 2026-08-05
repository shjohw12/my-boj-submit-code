#pragma GCC optimize("Ofast")
#pragma GCC optimize("unroll-loops")
#pragma GCC target("sse,sse2,sse3,ssse3,sse4,avx,avx2")
#include<bits/stdc++.h>
#define zmrl(x) int((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define fi first
#define se second
using namespace std;
using pii = pair<int,int>;
using ll = long long;
const ll inf = 1e9;

struct node {
    int le,ri,val;
};

int root[250250];
vector<node> tree;
int sz;

void init(int nidx, int st, int en) {
    if (st==en) return;
    tree.pb({0,0,0});
    tree[nidx].le=zmrl(tree)-1;
    init(tree[nidx].le, st, st+en>>1);
    tree.pb({0,0,0});
    tree[nidx].ri=zmrl(tree)-1;
    init(tree[nidx].ri, (st+en>>1)+1, en);
}

void update(int nidx, int st, int en, int uidx, int val) {
    if (st==en) return;
    int mid=st+en>>1;
    if (uidx<=mid) {
        int lidx=tree[nidx].le;
        tree.pb({tree[lidx].le, tree[lidx].ri, tree[lidx].val+val});
        update(tree[nidx].le=zmrl(tree)-1, st, mid, uidx, val);
    }
    else {
        int ridx=tree[nidx].ri;
        tree.pb({tree[ridx].le, tree[ridx].ri, tree[ridx].val+val});
        update(tree[nidx].ri=zmrl(tree)-1, mid+1, en, uidx, val);
    }
}

int solve(int nidx, int st, int en, int le, int ri) {
    if (ri < st || le > en) return 0;
    if (le <= st && en <= ri) return tree[nidx].val;
    return solve(tree[nidx].le, st, st+en>>1, le, ri)+solve(tree[nidx].ri, (st+en>>1)+1, en, le, ri);
}

int main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n,k; cin>>n>>k;
    vector<ll> zip;
    ll psum[250250];
    psum[0]=0;
    ll minprv=0, maxprv=0;
    ll le=n*inf, ri=-n*inf, kth;
    for (int i=1; i<=n; i++) {
        cin>>psum[i];
        zip.pb(psum[i]+=psum[i-1]);
        le=min(le, psum[i]-maxprv);
        ri=max(ri, psum[i]-minprv);
        minprv=min(minprv, psum[i]);
        maxprv=max(maxprv, psum[i]);
    }
    ll smax[250250];
    smax[n]=psum[n];
    for (int i=n-1; i>=1; i--) {
        smax[i]=max(smax[i+1], psum[i]);
    }
    sort(ahen(zip));
    zip.erase(unique(ahen(zip)), zip.end());
    sz=zmrl(zip);
    tree.pb({0,0,0});
    init(0, 0, sz-1);
    int idx[250250];
    for (int i=1; i<=n; i++) {
        tree[0].val+=1;
        update(0, 0, sz-1, idx[i]=lower_bound(ahen(zip), psum[i])-zip.begin(), 1);
    }
    for (int i=1; i<n; i++) {
        tree.pb({tree[root[i-1]].le, tree[root[i-1]].ri, tree[root[i-1]].val});
        tree[root[i]=zmrl(tree)-1].val-=1;
        update(root[i], 0, sz-1, idx[i], -1);
    }
    while (le<=ri) {
        ll mid=le+ri>>1;
        int cnt=0;
        for (int i=0; i<n&&cnt<k; i++) {
            if (smax[i+1]-psum[i]<mid) continue;
            cnt+=solve(root[i], 0, sz-1, lower_bound(ahen(zip), mid+psum[i])-zip.begin(), sz-1);
        }
        if (cnt>=k) {
            le=mid+1;
            kth=mid;
        }
        else {
            ri=mid-1;
        }
    }
    priority_queue<ll, vector<ll>, greater<ll> > pq;
    vector<ll> res;
    for (int i=1; i<=n; i++) {
        if (psum[i]>kth) res.pb(psum[i]);
        vector<ll> tmp;
        while (zmrl(pq) && pq.top()+kth<psum[i]) {
            tmp.pb(pq.top());
            res.pb(psum[i]-pq.top());
            pq.pop();
        }
        for (auto &cur: tmp) {
            pq.push(cur);
        }
        pq.push(psum[i]);
    }
    sort(ahen(res), greater<ll>());
    for (auto &cur: res) {
        cout<<cur<<' ';
    }
    k-=zmrl(res);
    while (k--) {
        cout<<kth<<' ';
    }
    return 0;
}