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


const unsigned int mod = -1 ^ (1 << 31);

inline int MOD(unsigned long long x) {
    x = (x >> 31) + (x & mod);
    return (x >> 31) + (x & mod);
}

using hsh = array<unsigned int, 2>;

hsh operator+(hsh l, hsh r) {
    for (int i = 0; i < 2; i++) {
        if ((l[i] += r[i]) > mod) {
            l[i] -= mod;
        }
    }
    return l;
}

hsh operator-(hsh l, hsh r) {
    for (int i = 0; i < 2; i++) {
        int t = int(l[i]) - int(r[i]);
        if (t <= 0) {
            t += mod;
        }
        l[i] = t;
    }
    return l;
}

hsh operator*(hsh l, hsh r) {
    for (int i = 0; i < 2; i++) {
        l[i] = MOD((unsigned long long)(l[i]) * r[i]);
    }
    return l;
}


struct myhash {
    size_t operator()(const hsh &p) const {
        return hash<unsigned long long>()((unsigned long long)(p[0]) << 32 | p[1]);
    };
};


using myset = gp_hash_table<hsh, null_type, myhash>;

hsh pw[200200] = { {1,1} };

const hsh I = { 127, 257 };

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    for (int i = 1; i <= 200'000; i++) {
        pw[i] = pw[i - 1] * I;
    }

    int n; string s; cin >> n >> s;

    int res = 0;

    for (int le = 1, ri = n - 1; le <= ri;) {
        int mid = (le + ri) / 2;
        //
        hsh H = { 0,0 };
        bool ok = false;
        myset se;

        for (int lp = 0, rp = -1;;) {

            while (rp - lp + 1 < mid) {
                ++rp;
                H = H + pw[mid - 1 - rp + lp] * hsh({ s[rp], s[rp] });
            }

            if (se.find(H) != se.end()) {
                ok = true;
                break;
            }

            se.insert(H);

            if (rp == n - 1) {
                break;
            }

            H = H - pw[mid - 1] * hsh({ s[lp], s[lp] });

            H = H * I;
            ++lp;
        }

        if (ok) {
            res = mid;
            le = mid + 1;
        }
        else {
            ri = mid - 1;
        }
    }

    cout << res << '\n';






    return 0;
}