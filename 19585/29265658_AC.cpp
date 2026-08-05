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

using namespace __gnu_pbds;

const int mod1 = int(1e9) + 7;
const int mod2 = -1 ^ (1<<31);

int pw1[2020] = {1};
int pw2[2020] = {1};

inline int MOD(ll x) {
    x += mod2;
    x = (x>>31) + (x&mod2);
    return (x>>31) + (x&mod2);
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    gp_hash_table<ll,null_type> T1;
    gp_hash_table<ll,null_type> T2;

    for (int i=1; i<=2000; i++) {
        pw1[i] = ll(pw1[i-1])*257%mod1;
    }
    for (int i=1; i<=2000; i++) {
        pw2[i] = MOD(ll(pw2[i-1])*257);
    }

    int n,m; cin>>n>>m;
    while (n--) {
        int hash1 = 0, hash2 = 0;
        string s; cin>>s;
        for (int i=0; i<sz(s); i++) {
            hash1 += ll(pw1[i])*s[i]%mod1;
            if (hash1 >= mod1) hash1 -= mod1;
            hash2 = MOD(hash2 + ll(pw2[i])*s[i]);
        }
        T1.insert((ll(hash1))<<32 | ll(hash2));
    }
    while (m--) {
        int hash1 = 0, hash2 = 0;
        string s; cin>>s;
        reverse(all(s));
        for (int i=0; i<sz(s); i++) {
            hash1 += ll(pw1[i])*s[i]%mod1;
            if (hash1 >= mod1) hash1 -= mod1;
            hash2 = MOD(hash2 + ll(pw2[i])*s[i]);
        }
        T2.insert((ll(hash1))<<32 | ll(hash2));
    }


    int q; cin>>q;
    while (q--) {
        int pf_hash1 = 0, pf_hash2 = 0;
        int sf_hash1 = 0, sf_hash2 = 0;

        string s; cin>>s;
        reverse(all(s));
        for (int i=0; i<sz(s); i++) {
            sf_hash1 += ll(s[i])*pw1[i]%mod1;
            if (sf_hash1 >= mod1) sf_hash1 -= mod1;
            sf_hash2 = MOD(sf_hash2 + ll(s[i])*pw2[i]);
        }

        bool yes = 0;

        reverse(all(s));
        for (int i=0, j=sz(s)-1; i<sz(s)-1; i++, j--) {
            pf_hash1 += ll(s[i])*pw1[i]%mod1;
            if (pf_hash1 >= mod1) pf_hash1 -= mod1;
            pf_hash2 = MOD(pf_hash2 + ll(s[i])*pw2[i]);


            sf_hash1 -= ll(s[i])*pw1[j]%mod1;
            if (sf_hash1 < 0) sf_hash1 += mod1;
            sf_hash2 = MOD(sf_hash2 - ll(s[i])*pw2[j]);

            if (T1.find((ll(pf_hash1))<<32 | ll(pf_hash2)) == T1.end()) continue;
            if (T2.find((ll(sf_hash1))<<32 | ll(sf_hash2)) != T2.end()) {
                yes = 1;
                break;
            }
        }

        cout<<(yes ? "Yes" : "No")<<'\n';
    }


    return 0;
}