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

int n;
int A[250250];

int lca(int le, int ri) {
    if (le==ri) return A[le];
    int L = lca(le, le+ri>>1);
    int R = lca((le+ri>>1)+1, ri);
    if (L>R) swap(L,R);
    int cnt = __builtin_clzll(L) - __builtin_clzll(R);
    while (cnt--) R>>=1;
    while (L!=R) {
        L>>=1;
        R>>=1;
    }
    return L;
}

signed main() {
    ios_base::sync_with_stdio(0); cin.tie(0);
    cin>>n;
    for (int i=1; i<=n; i++) cin>>A[i];
    int root = lca(1,n);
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