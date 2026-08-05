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

const int mod = -1 ^ (1 << 31);

inline int MOD(ll x) {
    x += mod;
    x = (x >> 31) + (x & mod);
    return (x >> 31) + (x & mod);
}

int pw[2020] = {1};

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    for (int i=1; i<=2000; i++) {
        pw[i] = MOD(257LL*pw[i-1]);
    }

    gp_hash_table<int,null_type> table1;
    gp_hash_table<int,null_type> table2;


    int n,m; cin>>n>>m;
    while (n--) {
        string s; cin>>s;
        int hash = 0;
        for (int i=0; i<sz(s); i++) {
            hash = MOD(hash + ll(pw[i])*s[i]);
        }
        table1.insert(hash);
    }
    while (m--) {
        string s; cin>>s;
        reverse(all(s));
        int hash = 0;
        for (int i=0; i<sz(s); i++) {
            hash = MOD(hash + ll(pw[i])*s[i]);
        }
        table2.insert(hash);
    }

    int q; cin>>q;
    while (q--) {
        string s; cin>>s;
        string t = s; reverse(all(t));

        int phash = 0, shash = 0;

        for (int i=0; i<sz(t); i++) {
            shash = MOD(shash + ll(pw[i])*t[i]);
        }

        bool yes = 0;

        for (int i=0, j=sz(s)-1; i<sz(s)-1; i++, j--) {
            phash = MOD(phash + ll(pw[i])*s[i]);

            shash -= MOD(ll(pw[j])*s[i]);
            if (shash < 0) shash += mod;

            if (table1.find(phash) != table1.end() && table2.find(shash) != table2.end()) {
                yes = 1;
                break;
            }
        }
        cout<<(yes ? "Yes" : "No")<<'\n';
    }
    return 0;
}