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

using ull = unsigned long long;

const int mod = int(1e9) + 7;

inline int MOD(ll x) {
    x += mod;
    x = (x >> 31) + (x & mod);
    return int((x >> 31) + (x & mod));
}

int pw1[2020] = {1};
ull pw2[2020] = {1};

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    for (int i=1; i<=2000; i++) {
        pw1[i] = MOD(ll(pw1[i-1])*257);
    }
    for (int i=1; i<=2000; i++) {
        pw2[i] = pw2[i-1]*257;
    }

    using pp = pair<int,ull>;

    vector<pp> v1,v2;

    int n,m; cin>>n>>m;
    while (n--) {
        string s; cin>>s;
        int hash1 = 0;
        ull hash2 = 0;
        for (int i=0; i<sz(s); i++) {
            hash1 = MOD(hash1 + ll(s[i])*pw1[i]);
            hash2 += pw2[i]*s[i];
        }
        v1.push_back(pp(hash1, hash2));
    }
    while (m--) {
        string s; cin>>s;
        reverse(all(s));
        int hash1 = 0;
        ull hash2 = 0;
        for (int i=0; i<sz(s); i++) {
            hash1 = MOD(hash1 + ll(s[i])*pw1[i]);
            hash2 += pw2[i]*s[i];
        }
        v2.push_back(pp(hash1, hash2));
    }


    sort(all(v1)); sort(all(v2));

    int q; cin>>q;
    while (q--) {
        string s; cin>>s;
        string t = s; reverse(all(t));

        int pf_hash1 = 0;
        ull pf_hash2 = 0;

        int sf_hash1 = 0;
        ull sf_hash2 = 0;

        for (int i=0; i<sz(t); i++) {
            sf_hash1 = MOD(sf_hash1 + ll(t[i])*pw1[i]);
            sf_hash2 += pw2[i]*t[i];
        }

        bool yes = 0;

        for (int i=0, j=sz(s)-1; i<sz(s)-1; i++, j--) {
            pf_hash1 = MOD(pf_hash1 + ll(s[i])*pw1[i]);
            pf_hash2 += pw2[i]*s[i];

            sf_hash1 = MOD(ll(sf_hash1) - MOD(ll(s[i])*pw1[j]) + mod);
            sf_hash2 -= pw2[j]*s[i];


            auto it = lower_bound(all(v1), pp(pf_hash1, pf_hash2));
            if (it == v1.end() || *it != pp(pf_hash1, pf_hash2)) continue;


            it = lower_bound(all(v2), pp(sf_hash1, sf_hash2));
            if (it != v2.end() && *it == pp(sf_hash1, sf_hash2)) {
                yes = 1;
                break;
            }
        }
        cout<<(yes ? "Yes" : "No")<<'\n';
    }



    return 0;
}