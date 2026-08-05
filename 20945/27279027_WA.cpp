#include<bits/stdc++.h>
#define int long long
#define double long double
#define sz(x) (int)(x).size()
#define all(x) (x).begin(),(x).end()
#define pb push_back
#define x first
#define y second
using namespace std;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

int n;
int A[100100<<1];
int tree[100100];

int sumq(int idx) {
    int ret = 0;
    for (; idx; idx-=idx&-idx) {
        ret += tree[idx];
    }
    return ret;
}

void update(int idx, int val) {
    for (; idx<=n; idx+=idx&-idx) {
        tree[idx] += val;
    }
}


signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    cout<<fixed<<setprecision(10);
    int k; cin>>n>>k;
    for (int i=1; i<=n; i++) cin>>A[i];
    memcpy(A+n+1, A+1, sizeof(int)*(n-1));
    int lp=1, rp=0;
    multiset<int> se;
    int res = k;
    while (1) {
        while (rp<lp) {
            se.insert(A[++rp]);
            if (se.count(A[rp]) == 1) {
                update(A[rp], 1);
            }
        }
        int le = *se.begin();
        int ri = *prev(se.end());
        int ret = sumq(ri) - sumq(le-1);
        int t = ri-le+1 - ret + max(0LL, k - (ri-le+1));
        if (t >= res) {
            if (lp==2*n-1) break;
            se.erase(se.find(A[lp]));
            if (se.count(A[lp]) == 0) {
                update(A[lp], -1);
            }
            ++lp;
        }
        else {
            res = t;
            if (rp==2*n-1) break;
            se.insert(A[++rp]);
            if (se.count(A[rp]) == 1) {
                update(A[rp], 1);
            }
        }
    }
    cout<<res<<'\n';
    return 0;
}