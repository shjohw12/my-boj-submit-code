#include<bits/stdc++.h>
#include<ext/pb_ds/assoc_container.hpp>
using namespace __gnu_pbds;
// #define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;


const int mod = int(1e9) + 7;

int POW(int a, int b) {
    int ret = 1;
    for (; b; b >>= 1, a = ll(a) * a % mod) {
        if (b & 1) {
            ret = ll(ret) * a % mod;
        }
    }
    return ret;
}

void add(int &a, int b) {
    a += b;
    if (a >= mod) {
        a -= mod;
    }
    if (a < 0) {
        a += mod;
    }
}

using myset = gp_hash_table<ll, null_type>;


int H1[3003003];
int H2[3003003];


signed main() {
    ios::sync_with_stdio(0); cin.tie(0);


    int n; cin >> n;
    vector<string> pat(n);

    myset se1, se2;

    for (auto &p : pat) {
        cin >> p;
        int hsh1 = 0, hsh2 = 0;
        for (int i = 0, h1 = 1, h2 = 1; i < sz(p); i++, h1 = h1 * 127LL % mod, h2 = h2 * 257LL % mod) {
            add(hsh1, ll(p[i]) * h1 % mod);
            add(hsh2, ll(p[i]) * h2 % mod);
        }
        se1.insert(ll(hsh1) << 32 | hsh2);

        hsh1 = 0, hsh2 = 0;
        for (int i = sz(p) - 1, h1 = 1, h2 = 1; i >= 0; i--, h1 = h1 * 127LL % mod, h2 = h2 * 257LL % mod) {
            add(hsh1, ll(p[i]) * h1 % mod);
            add(hsh2, ll(p[i]) * h2 % mod);
        }
        se2.insert(ll(hsh1) << 32 | hsh2);
    }

    string s; cin >> s;

    vector<int> pf, sf;

    for (int i = 0, h1 = 1, h2 = 1, hsh1 = 0, hsh2 = 0; i < sz(s); i++, h1 = h1 * 127LL % mod, h2 = h2 * 257LL % mod) {
        add(hsh1, ll(s[i]) * h1 % mod);
        add(hsh2, ll(s[i]) * h2 % mod);

        H1[i] = hsh1;
        H2[i] = hsh2;

        if (se1.find(ll(hsh1) << 32 | hsh2) != se1.end()) {
            pf.push_back(i + 1);
        }
    }

    for (int i = sz(s) - 1, h1 = 1, h2 = 1, hsh1 = 0, hsh2 = 0; i >= 0; i--, h1 = h1 * 127LL % mod, h2 = h2 * 257LL % mod) {
        add(hsh1, ll(s[i]) * h1 % mod);
        add(hsh2, ll(s[i]) * h2 % mod);
        if (se2.find(ll(hsh1) << 32 | hsh2) != se2.end()) {
            sf.push_back(i - 1);
        }
    }

    int res = 0;

    for (auto i : pf) {
        for (auto j : sf) {
            if (i > j) {
                break;
            }

            int h1 = H1[j] - H1[i - 1];
            int h2 = H2[j] - H2[i - 1];
            add(h1, 0);
            add(h2, 0);

            h1 = ll(h1) * POW(POW(127, i), mod - 2) % mod;
            h2 = ll(h2) * POW(POW(257, i), mod - 2) % mod;

            if (se1.find(ll(h1) << 32 | h2) != se1.end()) {
                ++res;
            }
        }
    }


    cout << res << '\n';





    return 0;
}