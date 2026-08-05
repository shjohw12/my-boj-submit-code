#pragma GCC optimize("O3")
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
const int inf = 1e9;

int tree[250250];
int ttree[250250];
int sz;

int solve(int idx) {
    int ret=0;
    while (idx) {
        ret+=tree[idx];
        idx-=(idx&-idx);
    }
    return ret;
}

void update(int idx, int val) {
    while (idx<=sz) {
        tree[idx]+=val;
        idx+=(idx&-idx);
    }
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
    sort(ahen(zip));
    zip.erase(unique(ahen(zip)), zip.end());
    sz=zmrl(zip);
    int idx[250250];
    for (int i=1; i<=n; i++) {
        update(idx[i]=lower_bound(ahen(zip), psum[i])-zip.begin()+1, 1);
    }
    memcpy(ttree, tree, sizeof(int)*(sz+5));
    bool flag = false;
    while (le<=ri) {
        if (flag) {
            memcpy(tree, ttree, sizeof(int)*(sz+5));
        }
        flag = true;
        ll mid=le+ri>>1;
        int cnt=0;
        int x = lower_bound(ahen(zip),mid)-zip.begin()+1;
        cnt+=solve(sz)-solve(x-1);
        for (int i=1;; i++) {
            update(idx[i],-1);
            if (i==n) break;
            x = lower_bound(ahen(zip),mid+psum[i])-zip.begin()+1;
            cnt+=solve(sz)-solve(x-1);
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