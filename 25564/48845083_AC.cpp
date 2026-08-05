#include<bits/stdc++.h>
// #define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;




// manacher
int ma[555555 * 2];

void init(string s) {
    int n = sz(s);
    for (int i = 1, r = 0, p = 0; i < n; i++) {
        if (i <= r) {
            ma[i] = min(ma[2 * p - i], r - i);
        }
        while (i - ma[i] - 1 >= 0 && i + ma[i] + 1 < n && s[i - ma[i] - 1] == s[i + ma[i] + 1]) {
            ++ma[i];
        }
        if (r < i + ma[i]) {
            r = i + ma[i], p = i;
        }
    }
}

// R[i] = i를 시작 인덱스로 하는 substring이 될 수 있는 가장 큰 끝 인덱스
int R[555555];

struct Sa {
    int n;
    vector<int> sa, rnk, rnk_nxt, idx, cnt, lcp;

    Sa(string s) : n(sz(s)), sa(n), rnk(2 * n), rnk_nxt(2 * n), idx(n), cnt(max(n, int(128)) + 1), lcp(n) {
        for (int i = 0; i < n; i++) {
            sa[i] = i;
            rnk[i] = s[i];
        }
        for (int d = 1;; d <<= 1) {
            fill(all(cnt), 0);
            for (int i = 0; i < n; i++) {
                ++cnt[rnk[i + d]];
            }
            for (int i = 1; i < sz(cnt); i++) {
                cnt[i] += cnt[i - 1];
            }
            for (int i = n - 1; i >= 0; i--) {
                idx[--cnt[rnk[i + d]]] = i;
            }
            fill(all(cnt), 0);
            for (int i = 0; i < n; i++) {
                ++cnt[rnk[i]];
            }
            for (int i = 1; i < sz(cnt); i++) {
                cnt[i] += cnt[i - 1];
            }
            for (int i = n - 1; i >= 0; i--) {
                sa[--cnt[rnk[idx[i]]]] = idx[i];
            }
            rnk_nxt[sa[0]] = 1;
            for (int i = 1; i < n; i++) {
                rnk_nxt[sa[i]] = rnk_nxt[sa[i - 1]] + (rnk[sa[i - 1]] != rnk[sa[i]] || rnk[sa[i - 1] + d] != rnk[sa[i] + d]);
            }
            swap(rnk, rnk_nxt);
            if (rnk[sa[n - 1]] == n) {
                break;
            }
        }
        for (int i = 0; i < n; i++) {
            --rnk[i];
        }
        for (int i = 0, k = 0; i < n; i++) {
            if (rnk[i] != n - 1) {
                int j = sa[rnk[i] + 1];
                while (i + k < n && j + k < n && s[i + k] == s[j + k]) {
                    ++k;
                }
                lcp[rnk[i]] = k ? k-- : 0;
            }
        }
    }
    long long solve(bool f) {
        long long ret = 0;
        for (int i = 0; i < n; i++) {
            int l = i == 0 ? 0 : lcp[i - 1];
            ret += n - sa[i] - l;
            if (f == false) {
                ret -= max(0, R[sa[i]] - sa[i] + 1 - l);
            }
        }
        return ret;
    }
};


signed main() {

    ios::sync_with_stdio(0);
    cin.tie(0);
    cout << fixed << setprecision(20);

    int n, k; cin >> n >> k;
    string t; cin >> t;

    Sa sa(t);

    if (k == 1) {
        cout << sa.solve(true) << '\n';
        return 0;
    }

    string s(2 * n - 1, '#');
    for (int i = 0, j = 0; i < sz(s); i += 2, j++) {
        s[i] = t[j];
    }

    init(s);

    multiset<int> se;
    vector<vector<int>> v(n);

    for (int i = 0; i < 2 * n - 1; i++) {
        if (ma[i] > 0) {
            int l = i - ma[i];
            int r = i + ma[i];
            if (s[l] == '#') {
                ++l;
                --r;
            }
            l /= 2, r /= 2;

            int len = r - l + 1;

            if (len >= k) {
                int t = (len - k) / 2;

                l += t;
                r -= t;

                if (l <= r) {
                    assert(l >= 0 && r < n);
                    v[l].push_back(r);
                    se.insert(r);
                }
            }
        }
    }

    for (int i = 0; i < n; i++) {
        R[i] = sz(se) == 0 ? n - 1 : (*se.begin()) - 1;
        for (auto r : v[i]) {
            se.erase(se.find(r));
        }
    }

    cout << sa.solve(false) << '\n';



    return 0;
}