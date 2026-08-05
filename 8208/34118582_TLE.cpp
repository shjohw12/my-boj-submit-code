#include<bits/stdc++.h>
#pragma GCC target("sse,sse2,sse3,ssse3,sse4,popcnt,abm,mmx,avx,avx2,fma")
// #define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;


char A[1001001];
int cnt[26][1001001];
vector<int> v[26];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);


    int n; cin >> n >> (A + 1);

    for (int i = 1; i <= n; i++) {
        v[A[i] - 'a'].push_back(i);
        cnt[A[i] - 'a'][i] = 1;
    }

    for (int i = 0; i < 26; i++) {
        for (int j = 1; j <= n; j++) {
            cnt[i][j] += cnt[i][j - 1];
        }
    }

    int res = 0;

    // x = mn, y = mx
    for (int x = 0; x < 26; x++) {
        if (sz(v[x]) == 0) {
            continue;
        }
        for (int y = x + 1; y < 26; y++) {
            if (sz(v[y]) == 0) {
                continue;
            }

            vector<int> t(sz(v[x]) + sz(v[y]));
            merge(all(v[x]), all(v[y]), t.begin());

            for (int tt = 2; tt; tt--) {
                vector<pi> pf(sz(t)), sf(sz(t));

                pf[0].first = (A[t[0]] - 'a' == y ? 1 : -1);
                pf[0].second = t[0];

                for (int i = 1; i < sz(t); i++) {
                    pf[i].first = (A[t[i]] - 'a' == y ? 1 : -1);
                    if (pf[i - 1].first > 0) {
                        pf[i].first += pf[i - 1].first;
                        pf[i].second = pf[i - 1].second;
                    }
                    else {
                        pf[i].second = t[i];
                    }
                }

                sf.back().first = (A[t.back()] - 'a' == y ? 1 : -1);
                sf.back().second = t.back();

                for (int i = sz(t) - 2; i >= 0; i--) {
                    sf[i].first = (A[t[i]] - 'a' == y ? 1 : -1);
                    if (sf[i + 1].first > 0) {
                        sf[i].first += sf[i + 1].first;
                        sf[i].second = sf[i + 1].second;
                    }
                    else {
                        sf[i].second = t[i];
                    }
                }


                for (int i = 0; i < sz(t); i++) {
                    if (A[t[i]] - 'a' == x) {
                        int val = pf[i].first + sf[i].first;
                        if (val + 1 <= res) {
                            continue;
                        }

                        int le = pf[i].second, ri = sf[i].second;

                        int mn = cnt[x][ri] - cnt[x][le - 1];
                        int mx = cnt[y][ri] - cnt[y][le - 1];

                        bool ok = 1;

                        for (int j = 0; j < 26; j++) {
                            if (x == j || x == y) {
                                continue;
                            }
                            int cur = cnt[j][ri] - cnt[j][le - 1];
                            if (cur > 0) {
                                if (cur < mn || cur > mx) {
                                    ok = 0;
                                    break;
                                }
                            }
                        }

                        if (ok) {
                            res = max(res, val + 1);
                        }
                    }
                }

                swap(x, y);
            }

        }
    }



    cout << res << '\n';


    return 0;
}