#include<bits/stdc++.h>
#define zmrl(x) int((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define fi first
#define se second
using namespace std;
using pii = pair<int,int>;
const int inf = 1e9;

struct ship {
    int x,y,xx,yy,w;
};

int minquery(int le, int ri, int sz, int *T) {
    int ret = inf;
    for (le+=sz, ri+=sz; le<=ri; le>>=1, ri>>=1) {
        if (le&1) ret=min(ret, T[le++]);
        if (~ri&1) ret=min(ret, T[ri--]);
    }
    return ret;
}

int main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int TC; cin>>TC;
    for (int tc=1; tc<=TC; tc++) {
        int k,l; cin>>k>>k>>l;
        ship S[100100];
        for (int i=1; i<=k; i++) {
            cin>>S[i].x>>S[i].y>>S[i].xx>>S[i].yy>>S[i].w;
            if (S[i].x>S[i].xx) swap(S[i].x,S[i].xx);
            if (S[i].y>S[i].yy) swap(S[i].y,S[i].yy);
        }
        sort(S+1, S+k+1, [](ship &s1, ship &s2){
            return s1.w>s2.w;
        });
        vector<int> vzip, hzip;
        pii R[100100];
        for (int i=1; i<=l; i++) {
            cin>>R[i].fi>>R[i].se;
            if (R[i].se) vzip.pb(R[i].fi);
            else hzip.pb(R[i].fi);
        }
        int vtree[100100<<1], htree[100100<<1];
        sort(ahen(vzip));
        vzip.erase(unique(ahen(vzip)), vzip.end());
        int vsz = zmrl(vzip);
        for (int i=vsz; i<vsz<<1; i++) vtree[i] = 0;
        sort(ahen(hzip));
        hzip.erase(unique(ahen(hzip)), hzip.end());
        int hsz = zmrl(hzip);
        for (int i=hsz; i<hsz<<1; i++) htree[i] = 0;
        for (int i=1; i<=l; i++) {
            if (R[i].se) {
                int idx = lower_bound(ahen(vzip), R[i].fi)-vzip.begin();
                if (!vtree[vsz+idx]) vtree[vsz+idx] = i;
            }
            else {
                int idx = lower_bound(ahen(hzip), R[i].fi)-hzip.begin();
                if (!htree[hsz+idx]) htree[hsz+idx] = i;
            }
        }
        for (int i=vsz-1; i; i--) vtree[i] = min(vtree[i<<1], vtree[i<<1|1]);
        for (int i=hsz-1; i; i--) htree[i] = min(htree[i<<1], htree[i<<1|1]);
        vector<int> res(l+5, 0);
        for (int i=1; i<=k; i++) {
            int hlo = lower_bound(ahen(hzip), S[i].y) - hzip.begin();
            int hhi = upper_bound(ahen(hzip), S[i].yy) - hzip.begin() - 1;
            int vle = lower_bound(ahen(vzip), S[i].x) - vzip.begin();
            int vri = upper_bound(ahen(vzip), S[i].xx) - vzip.begin() - 1;
            int mmin = min(minquery(hlo, hhi, hsz, htree), minquery(vle, vri, vsz, vtree));
            if (mmin != inf && !res[mmin]) res[mmin] = S[i].w;
        }
        for (int i=1; i<=l; i++) cout<<res[i]<<'\n';
    }
    return 0;
}