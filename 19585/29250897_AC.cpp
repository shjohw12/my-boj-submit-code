#include<bits/extc++.h>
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

const int mod = int(1e9) + 7;

using ull = unsigned long long;

int pw1[2020] = {1};
ull pw2[2020] = {1};

using namespace __gnu_pbds;

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    for (int i=1; i<=2000; i++) {
        pw1[i] = 257LL*pw1[i-1]%mod;
    }
    for (int i=1; i<=2000; i++) {
        pw2[i] = pw2[i-1]*257;
    }

    gp_hash_table<int,int> se1;
    gp_hash_table<ull,int> u_se1;

    gp_hash_table<int,int> se2;
    gp_hash_table<ull,int> u_se2;

    int n,m; cin>>n>>m;
    while (n--) {
        string s; cin>>s;
        int hsh1 = 0;
        ull hsh2 = 0;
        for (int i=0; i<sz(s); i++) {
            hsh1 += ll(s[i])*pw1[i]%mod;
            if (hsh1 >= mod) hsh1 -= mod;
            hsh2 += pw2[i]*ull(s[i]);
        }
        se1[hsh1] = n;
        u_se1[hsh2] = n;
    }
    while (m--) {
        string s; cin>>s;
        reverse(all(s));
        int hsh1 = 0;
        ull hsh2 = 0;
        for (int i=0; i<sz(s); i++) {
            hsh1 += ll(s[i])*pw1[i]%mod;
            if (hsh1 >= mod) hsh1 -= mod;
            hsh2 += pw2[i]*ull(s[i]);
        }
        se2[hsh1] = m;
        u_se2[hsh2] = m;
    }

    int q; cin>>q;
    while (q--) {
        string s; cin>>s;
        string t=s; reverse(all(t));

        int pf_hsh1 = 0;
        ull pf_hsh2 = 0;

        int sf_hsh1 = 0;
        ull sf_hsh2 = 0;

        for (int i=0; i<sz(t); i++) {
            sf_hsh1 += ll(t[i])*pw1[i]%mod;
            if (sf_hsh1 >= mod) sf_hsh1 -= mod;
            sf_hsh2 += pw2[i]*ull(t[i]);
        }

        bool yes = 0;

        for (int i=0, j=sz(s)-1; i<sz(s)-1; i++, j--) {
            pf_hsh1 += ll(s[i])*pw1[i]%mod;
            if (pf_hsh1 >= mod) pf_hsh1 -= mod;
            pf_hsh2 += pw2[i]*ull(s[i]);

            sf_hsh1 -= ll(s[i])*pw1[j]%mod;
            if (sf_hsh1 < 0) sf_hsh1 += mod;
            sf_hsh2 -= pw2[j]*ull(s[i]);

            auto it = se1.find(pf_hsh1);
            if (it == se1.end()) continue;
            auto jt = u_se1.find(pf_hsh2);
            if (jt == u_se1.end()) continue;
            if (it->y != jt->y) continue;

            it = se2.find(sf_hsh1);
            if (it == se2.end()) continue;
            jt = u_se2.find(sf_hsh2);
            if (jt == u_se2.end()) continue;
            if (it->y != jt->y) continue;

            yes = 1;
            break;
        }


        cout<<(yes ? "Yes" : "No")<<'\n';
    }


    return 0;
}