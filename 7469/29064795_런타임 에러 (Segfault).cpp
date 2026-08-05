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

struct node {
    int le,ri,val;
};

const int N = 100100;

int A[N];
node tree[N*__lg(N)];
int sz = 1;

int cnt;

int root[N];

void init(int nidx, int st, int en) {
    if (st == en) return;
    tree[nidx].le = sz++;
    init(tree[nidx].le, st, st+en>>1);
    tree[nidx].ri = sz++;
    init(tree[nidx].ri, (st+en>>1)+1, en);
}

void update(int nidx, int st, int en, int uidx, int val) {
    tree[nidx].val += val;
    if (st == en) return;

    if (uidx <= (st+en>>1)) {
        int lidx = tree[nidx].le;
        tree[tree[nidx].le = sz] = tree[lidx];
        update(sz++, st, st+en>>1, uidx, val);
    }
    else {
        int ridx = tree[nidx].ri;
        tree[tree[nidx].ri = sz] = tree[ridx];
        update(sz++, (st+en>>1)+1, en, uidx, val);
    }
}

int sumq(int nidx, int st, int en, int le, int ri) {
    if (ri < st || le > en || le > ri) return 0;
    if (le <= st && en <= ri) return tree[nidx].val;
    return sumq(tree[nidx].le, st, st+en>>1, le, ri) + sumq(tree[nidx].ri, (st+en>>1)+1, en, le, ri);
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n,q; cin>>n>>q;
    vector<int> zip(n);
    for (int i=1; i<=n; i++) {
        cin>>A[i];
        zip[i-1] = A[i];
    }

    sort(all(zip));
    zip.erase(unique(all(zip)), zip.end());
    cnt = sz(zip);


    init(0, 0, cnt-1);


    for (int i=1; i<=n; i++) {
        A[i] = lower_bound(all(zip), A[i]) - zip.begin();
        tree[root[i] = sz] = tree[root[i-1]];
        update(sz++, 0, cnt-1, A[i], 1);
    }

    while (q--) {
        int a,b,k; cin>>a>>b>>k;
        int here = -1;
        for (int le=0, ri=cnt-1; le<=ri;) {
            int mid = (le+ri)/2;
            int sum = sumq(root[b], 0, cnt-1, 0, mid) - sumq(root[a-1], 0, cnt-1, 0, mid);
            if (sum >= k) {
                here = mid;
                ri = mid - 1;
            }
            else {
                le = mid + 1;
            }
        }
        assert(~here);
        cout<<zip[here]<<'\n';
    }



    return 0;
}