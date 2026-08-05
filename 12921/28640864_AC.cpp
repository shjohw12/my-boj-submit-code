#pragma comment(linker,"/stack:200000000")
#pragma GCC optimize("Ofast,unroll-loops")
#pragma GCC target("sse,sse2,sse3,ssse3,sse4,popcnt,abm,mmx,avx,tune=native")
#include<bits/stdc++.h>
// #define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
#define x first
#define y second
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

using qi = tuple<int,int,int,int>;

struct cmp {
    bool operator()(const qi &q1, const qi &q2) const {
        return get<0>(q1) < get<0>(q2);
    }
};

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n,x0,a,b; cin>>n>>x0>>a>>b;

    int q; cin>>q;
    using qi = tuple<int,int,int,int>;
    vector<qi> query(q);
    const int mod = 1e9+7;
    for (auto &[mid,le,ri,kth] : query) {
        cin>>kth;
        ++kth;
        le=0, ri=mod-1;
        mid = (le+ri>>1);
    }

    ll res = 0;

    while (sz(query)) {

        sort(all(query), cmp());

        int sz = sz(query);

        vector<int> Cnt(sz+1, 0);

        int x = x0;

        ++Cnt[lower_bound(all(query), qi(x,0,0,0), cmp()) - query.begin()];

        for (int i=1; i<n; i++) {
            x = (ll(x)*a + b)%mod;
            ++Cnt[lower_bound(all(query), qi(x,0,0,0), cmp()) - query.begin()];
        }

        for (int i=1; i<sz; i++) Cnt[i] += Cnt[i-1];

        vector<qi> query_nxt;

        for (int i=0; i<sz; i++) {
            auto [mid,le,ri,kth] = query[i];
            if (Cnt[i] >= kth) {
                ri = mid;
            }
            else {
                le = mid+1;
            }
            if (le == ri) res += le;
            else {
                query_nxt.push_back(qi(le+ri>>1, le, ri, kth));
            }
        }

        swap(query, query_nxt);
    }

    cout<<res<<'\n';

    return 0;
}