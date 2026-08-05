#pragma GCC optimize("Ofast")
#pragma GCC optimize("unroll-loops")
#pragma GCC target("sse,sse2,sse3,ssse3,sse4,popcnt,abm,mmx,avx,tune=native")
#include<bits/stdc++.h>
#define int long long
#define zmrl(x) signed((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define mt make_tuple
#define fi first
#define se second
using namespace std;
using pi = pair<int,int>;

const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

signed main() {
    ios_base::sync_with_stdio(0); cin.tie(0);
    int n; cin>>n;
    int A[250250];
    for (int i=1; i<=n; i++) cin>>A[i];
    int root = A[1];
    for (int i=2; i<=n; i++) {
        int p = root, q = A[i];
        if (p>q) swap(p,q);
        int cnt = __builtin_clzll(p) - __builtin_clzll(q);
        assert(cnt>=0);
        while (cnt--) q>>=1;
        while (p!=q) {
            p>>=1;
            q>>=1;
        }
        root = p;
    }
    unordered_set<int> s; s.insert(root);
    int res = 1;
    for (int i=1; i<=n; i++) {
        int cur = A[i];
        int cnt = 0;
        while (!s.count(cur)) {
            cnt++;
            cur>>=1;
        }
        res += cnt;
        cur = A[i];
        while (cnt--) {
            s.insert(cur);
            cur>>=1;
        }
    }
    cout<<res<<'\n';
    return 0;
}