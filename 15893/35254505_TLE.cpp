#pragma GCC optimize("Ofast,unroll-loops")
#pragma GCC target("sse,sse2,sse3,ssse3,sse4,avx,avx2")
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


const unsigned mod = -1 ^ (1 << 31);

inline int MOD(unsigned long long x) {
    x = (x >> 31) + (x & mod);
    return (x >> 31) + (x & mod);
}

using hsh = pair<unsigned, unsigned>;

hsh operator+(hsh l, hsh r) {
    if ((l.first += r.first) > mod) {
        l.first -= mod;
    }

    if ((l.second += r.second) > mod) {
        l.second -= mod;
    }

    return l;
}

hsh operator-(hsh l, hsh r) {
    signed t = signed(l.first) - r.first;
    if (t <= 0) {
        t += mod;
    }
    l.first = t;

    t = signed(l.second) - r.second;
    if (t <= 0) {
        t += mod;
    }
    l.second = t;

    return l;
}

hsh operator*(hsh l, hsh r) {
    l.first = MOD((unsigned long long)(l.first) * r.first);
    l.second = MOD((unsigned long long)(l.second) * r.second);

    return l;
}

struct myhash {
    size_t operator()(const hsh &p) const {
        return hash<unsigned long long>()((unsigned long long)(p.first) << 32 | p.second);
    };
};

using myset = gp_hash_table<hsh, null_type, myhash>;

hsh pw[1001001] = { hsh(1, 1) };

const hsh I = hsh(127, 257);




signed main() {
    ios::sync_with_stdio(0); cin.tie(0);


    for (int i = 1; i <= 1'000'000; i++) {
        pw[i] = pw[i - 1] * I;
    }

    int n; cin >> n;
    vector<string> S(n);
    vector<string> T(n);

    int mn = inf;

    for (int i = 0; i < n; i++) {
        cin >> S[i];
        T[i] = S[i];
        reverse(all(T[i]));

        mn = min(mn, sz(S[i]));
    }

    int res = 0;

    // 짝수
    for (int le = 1, ri = mn / 2; le <= ri;) {
        int mid = (le + ri) / 2;

        int k = 2 * mid;

        vector<hsh> al;

        for (int x = 0; x < n; x++) {
            string &s = S[x], &t = T[x];


            hsh h = hsh(0, 0);

            vector<hsh> v(sz(s)), u(sz(s));

            for (int lp = 0, rp = -1;;) {
                while (rp - lp + 1 < k) {
                    ++rp;
                    h = h + pw[k - 1 - rp + lp] * hsh(s[rp], s[rp]);
                }
                v[lp] = h;

                if (rp == sz(s) - 1) {
                    break;
                }

                h = h - pw[k - 1] * hsh(s[lp], s[lp]);
                h = h * I;
                ++lp;
            }


            h = hsh(0, 0);

            for (int lp = 0, rp = -1;;) {
                while (rp - lp + 1 < k) {
                    ++rp;
                    h = h + pw[k - 1 - rp + lp] * hsh(t[rp], t[rp]);
                }
                u[lp] = h;

                if (rp == sz(s) - 1) {
                    break;
                }

                h = h - pw[k - 1] * hsh(t[lp], t[lp]);
                h = h * I;
                ++lp;
            }

            vector<hsh> match;

            for (int i = 0; i + k - 1 < sz(s); i++) {
                if (v[i] == u[sz(s) - k - i]) {
                    match.push_back(v[i]);
                }
            }

            sort(all(match));
            match.erase(unique(all(match)), match.end());

            for (auto i : match) {
                al.push_back(i);
            }
        }


        sort(all(al));

        bool ok = false;

        for (int i = 0; i < sz(al);) {
            int j = i;
            while (j < sz(al) && al[i] == al[j]) {
                ++j;
            }

            if (j - i == n) {
                ok = true;
                break;
            }

            i = j;
        }


        if (ok) {
            res = max(res, k);
            le = mid + 1;
        }
        else {
            ri = mid - 1;
        }
    }

    if (res == mn) {
        cout << res << '\n';
        return 0;
    }

    // 홀수
    for (int le = 1, ri = (mn + 1) / 2; le <= ri;) {
        int mid = (le + ri) / 2;

        int k = 2 * mid - 1;

        vector<hsh> al;

        for (int x = 0; x < n; x++) {
            string &s = S[x], &t = T[x];


            hsh h = hsh(0, 0);

            vector<hsh> v(sz(s)), u(sz(s));

            for (int lp = 0, rp = -1;;) {
                while (rp - lp + 1 < k) {
                    ++rp;
                    h = h + pw[k - 1 - rp + lp] * hsh(s[rp], s[rp]);
                }
                v[lp] = h;

                if (rp == sz(s) - 1) {
                    break;
                }

                h = h - pw[k - 1] * hsh(s[lp], s[lp]);
                h = h * I;
                ++lp;
            }


            h = hsh(0, 0);

            for (int lp = 0, rp = -1;;) {
                while (rp - lp + 1 < k) {
                    ++rp;
                    h = h + pw[k - 1 - rp + lp] * hsh(t[rp], t[rp]);
                }
                u[lp] = h;

                if (rp == sz(s) - 1) {
                    break;
                }

                h = h - pw[k - 1] * hsh(t[lp], t[lp]);
                h = h * I;
                ++lp;
            }

            vector<hsh> match;

            for (int i = 0; i + k - 1 < sz(s); i++) {
                if (v[i] == u[sz(s) - k - i]) {
                    match.push_back(v[i]);
                }
            }

            sort(all(match));
            match.erase(unique(all(match)), match.end());

            for (auto i : match) {
                al.push_back(i);
            }
        }


        sort(all(al));

        bool ok = false;

        for (int i = 0; i < sz(al);) {
            int j = i;
            while (j < sz(al) && al[i] == al[j]) {
                ++j;
            }

            if (j - i == n) {
                ok = true;
                break;
            }

            i = j;
        }


        if (ok) {
            res = max(res, k);
            le = mid + 1;
        }
        else {
            ri = mid - 1;
        }

    }


    cout << res << '\n';



    return 0;
}