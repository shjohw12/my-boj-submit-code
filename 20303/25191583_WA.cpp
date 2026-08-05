#include<bits/stdc++.h>
#define int long long
#define zmrl(x) signed((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define fi first
#define se second
using namespace std;
using pii = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

int root[30303];

int Find(int x) {
    return root[x] == x ? x : root[x] = Find(root[x]);
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n,m,k; cin>>n>>m>>k;
    int A[30303]; int Cnt[30303];
    for (int i=1; i<=n; i++) {
        cin>>A[i];
        root[i] = i;
        Cnt[i] = 1;
    }
    while (m--) {
        int a,b; cin>>a>>b;
        int fa=Find(a), fb=Find(b);
        if (fa==fb) continue;
        root[fa] = fb;
        Cnt[fb] += Cnt[fa];
        A[fb] += A[fa];
    }
    vector<bool> flag(n+5, false);
    vector<pii> v;
    for (int i=1; i<=n; i++) {
        int f = Find(i);
        if (flag[f]) continue;
        flag[f] = true;
        v.pb(mp(Cnt[f], A[f]));
    }
    sort(ahen(v));
    int sz = zmrl(v);
    int lp=0, rp=0, cnt=0, sum=0, res=0;
    while (rp<sz) {
        if (cnt<k) {
            res=max(res, sum);
            ++rp;
            cnt+=v[rp].fi;
            sum+=v[rp].se;
        }
        else if (cnt>=k) {
            cnt-=v[lp].fi;
            sum-=v[lp].se;
            ++lp;
        }
    }
    cout<<res<<'\n';
    return 0;
}