#include<bits/stdc++.h>
// #define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;



int tree[1001001];
list<int> leaf[1001001];
int sz;

void update(int idx, int val) {
    if (val == -1) {
        assert(sz(leaf[idx]));
        leaf[idx].pop_front();
    }
    else {
        leaf[idx].push_back(val);
    }

    idx += sz;
    idx >>= 1;


    int lval = sz(leaf[idx * 2 - sz]) ? leaf[idx * 2 - sz].front() : inf;
    int rval = sz(leaf[idx * 2 + 1 - sz]) ? leaf[idx * 2 + 1 - sz].front() : inf;

    tree[idx] = min(lval, rval);

    for (idx >>= 1; idx; idx >>= 1) {
        tree[idx] = min(tree[idx << 1], tree[idx << 1 | 1]);
    }
}

int solve(int le, int ri) {
    int ret = inf;
    for (le += sz, ri += sz; le <= ri; le >>= 1, ri >>= 1) {
        if (le & 1) {
            if (le >= sz) {
                ret = min(ret, sz(leaf[le - sz]) ? leaf[le - sz].front() : inf);
                ++le;
            }
            else {
                ret = min(ret, tree[le++]);
            }
        }
        if (~ri & 1) {
            if (ri >= sz) {
                ret = min(ret, sz(leaf[ri - sz]) ? leaf[ri - sz].front() : inf);
                --ri;
            }
            else {
                ret = min(ret, tree[ri--]);
            }
        }
    }


    return ret;
}





signed main() {
    ios::sync_with_stdio(0); cin.tie(0);



    int n; cin >> n;
    vector<int> a(n);
    for (auto &i : a) {
        cin >> i;
    }

    auto zip = a;

    sort(all(zip));
    zip.erase(unique(all(zip)), zip.end());

    sz = sz(zip);

    for (auto &i : a) {
        i = lower_bound(all(zip), i) - zip.begin();
    }

    int Q; cin >> Q;

    while (Q--) {
        int K; cin >> K;

        for (int i = 0; i < sz; i++) {
            tree[i] = inf;
            leaf[i].clear();
        }


        vector<int> dp(n);
        update(a[0], 0);

        for (int i = 1; i < n; i++) {
            dp[i] = min(solve(0, a[i]) + 1, solve(a[i] + 1, sz(zip) - 1));
            update(a[i], dp[i]);
            if (i - K >= 0) {
                update(a[i - K], -1);
            }
        }


        cout << dp.back() << '\n';
    }






    return 0;
}