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
using pp = pair<int, pii>;
const int mod = 1e9;

int Set[100100];
int Num[100100];

int Find(int x) {
    return Set[x]==x ? x : Set[x]=Find(Set[x]);
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n,m; cin>>n>>m;
    for (int i=1; i<=n; i++) {
        Set[i]=i;
        Num[i]=1;
    }
    vector<pp> eg(m);
    for (int i=0; i<m; i++) {
        cin>>eg[i].se.fi>>eg[i].se.se>>eg[i].fi;
    }
    sort(ahen(eg), greater<pp>());
    int res=0, cnt=0;
    for (auto &cur: eg) {
        int a=Find(cur.se.fi), b=Find(cur.se.se);
        if (a!=b) {
            cnt=(cnt+Num[a]*Num[b])%mod;
            Set[a]=b;
            Num[b]+=Num[a];
        }
        res=(res+cnt*cur.fi)%mod;
    }
    cout<<res<<'\n';
    return 0;
}