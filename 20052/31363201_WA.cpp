#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;





signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    string s; cin >> s;
    int n = sz(s);

    vector<int> st;
    vector<vector<int>> min_table(__lg(n) + 1, vector<int>(n)), max_table(__lg(n) + 1, vector<int>(n));
    fill(all(min_table[0]), inf);
    fill(all(max_table[0]), minf);

    for (int i = 0; i < n; i++) {
        if (s[i] == '(') st.push_back(i);
        else if (sz(st)) {
            min_table[0][i] = st.back();
            min_table[0][st.back()] = i;
            max_table[0][i] = st.back();
            max_table[0][st.back()] = i;
            st.pop_back();
        }
    }

    for (int i = 1; i <= __lg(n); i++) {
        for (int j = 0; j < n; j++) {
            min_table[i][j] = min_table[i - 1][j];
            max_table[i][j] = max_table[i - 1][j];
            if (j + (1 << i - 1) < n) {
                min_table[i][j] = min(min_table[i][j], min_table[i - 1][j + (1 << i - 1)]);
                max_table[i][j] = max(max_table[i][j], max_table[i - 1][j + (1 << i - 1)]);
            }
        }
    }

    auto rmq = [&](int le, int ri, bool mx) {
        int lg = __lg(ri - le + 1);
        if (mx) return max(max_table[lg][le], max_table[lg][ri - (1 << lg) + 1]);
        return min(min_table[lg][le], min_table[lg][ri - (1 << lg) + 1]);
    };

    int M; cin >> M;
    int res = 0;
    while (M--) {
        int l, r; cin >> l >> r;
        --l, --r;
        int mn = rmq(l, r, 0), mx = rmq(l, r, 1);
        // cout << mn << ' ' << mx << endl;
        if (l <= mn && mn <= r && l <= mx && mx <= r) ++res;
    }

    cout << res << '\n';

    return 0;
}