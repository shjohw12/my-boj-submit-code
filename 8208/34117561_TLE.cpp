#pragma GCC optimize("Ofast,unroll-loops")
#pragma GCC target("sse,sse2,sse3,ssse3,sse4,popcnt,abm,mmx,avx,avx2,fma,tune=native")
#include<bits/stdc++.h>
// #define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;


char A[1001001];
int cnt[1001001][26];
vector<int> v[26];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);


    int n; cin >> n >> (A + 1);

    for (int i = 1; i <= n; i++) {
        v[A[i] - 'a'].push_back(i);
        ++cnt[i][A[i] - 'a'];
        for (int j = 0; j < 26; j++) {
            cnt[i][j] += cnt[i - 1][j];
        }
    }

    int res = 0;

    // x = mn, y = mx
    for (int x = 0; x < 26; x++) {
        if (sz(v[x]) == 0) {
            continue;
        }
        for (int y = 0; y < 26; y++) {
            if (x == y || sz(v[y]) == 0) {
                continue;
            }

            vector<int> t(sz(v[x]) + sz(v[y]));
            merge(all(v[x]), all(v[y]), t.begin());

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

                    int le = pf[i].second, ri = sf[i].second;

                    int mx = minf, mn = inf;

                    for (int j = 0; j < 26; j++) {
                        int cur = cnt[ri][j] - cnt[le - 1][j];
                        if (cur > 0) {
                            mx = max(mx, cur);
                            mn = min(mn, cur);
                        }
                    }

                    if (mx == cnt[ri][y] - cnt[le - 1][y] && mn == cnt[ri][x] - cnt[le - 1][x]) {
                        res = max(res, val + 1);
                    }
                }
            }

        }
    }



    cout << res << '\n';


    return 0;
}