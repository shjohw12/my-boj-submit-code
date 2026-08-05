#include<bits/stdc++.h>
// #define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;


struct Segtree {
    vector<set<pi>> A;
    int node_size, bias;

    Segtree(int st, int en) : node_size(en - st + 1), bias(st), A((en - st + 1) * 2 + 5) {}

    Segtree(int st, int en, auto origin) : node_size(en - st + 1), bias(st), A((en - st + 1) * 2 + 5) {
        for (int i = node_size, j = st; j <= en; i++, j++) {
            A[i].insert(pi(origin[j], j));
        }

        for (int i = node_size - 1; i; i--) {
            A[i] = A[i << 1];
            set<pi> r = A[i << 1 | 1];

            auto it = A[i].begin();

            while (it != A[i].end()) {
                auto jt = r.lower_bound(pi(it->first, 0));
                if (jt != r.end() && jt->first == it->first) {
                    it = A[i].erase(it);
                    r.erase(jt);
                }
                else ++it;
            }

            A[i].insert(all(r));
        }

        // for (int i = node_size - 1; i; i--) {
        //     A[i] = min(A[i << 1], A[i << 1 | 1]);
        // }

        // for (int i = node_size - 1; i; i--) {
        //     A[i] = max(A[i << 1], A[i << 1 | 1]);
        // }
    }

    // sum query
    set<pi> solve(int le, int ri) {
        set<pi> ret;
        for (le += node_size - bias, ri += node_size - bias; le <= ri; le >>= 1, ri >>= 1) {
            if (le & 1) {
                auto it = A[le].begin();
                while (it != A[le].end()) {
                    auto jt = ret.lower_bound(pi(it->first, 0));
                    if (jt != ret.end() && jt->first == it->first) {
                        ret.erase(jt);
                    }
                    else ret.insert(*it);
                    ++it;
                }
                ++le;
            }
            if (~ri & 1) {
                auto it = A[ri].begin();
                while (it != A[ri].end()) {
                    auto jt = ret.lower_bound(pi(it->first, 0));
                    if (jt != ret.end() && jt->first == it->first) {
                        ret.erase(jt);
                    }
                    else ret.insert(*it);
                    ++it;
                }
                --ri;
            }
        }
        return ret;
    }

    // min query
    // int solve(int le, int ri) {
    //     int ret = inf;
    //     for (le += node_size - bias, ri += node_size - bias; le <= ri; le >>= 1, ri >>= 1) {
    //         if (le & 1) ret = min(ret, A[le++]);
    //         if (~ri & 1) ret = min(ret, A[ri--]);
    //     }
    //     return ret;
    // }

    // max query
    // int solve(int le, int ri) {
    //     int ret = minf;
    //     for (le += node_size - bias, ri += node_size - bias; le <= ri; le >>= 1, ri >>= 1) {
    //         if (le & 1) ret = max(ret, A[le++]);
    //         if (~ri & 1) ret = max(ret, A[ri--]);
    //     }
    //     return ret;
    // }

    // void update(int idx, int val) {
    //     A[idx += node_size - bias] = val;

    //     // A[idx += node_size - bias] += val;

    //     for (idx >>= 1; idx; idx >>= 1) {
    //         A[idx] = A[idx << 1] + A[idx << 1 | 1];

    //         // A[idx] = min(A[idx << 1], A[idx << 1 | 1]);

    //         // A[idx] = max(A[idx << 1], A[idx << 1 | 1]);
    //     }
    // }
};



signed main() {
    ios::sync_with_stdio(0); cin.tie(0);


    int TC; cin >> TC;
    while (TC--) {
        int n; cin >> n;
        vector<int> A(n);
        for (auto &i : A) cin >> i;
        Segtree tree(0, n - 1, A.begin());

        function<bool(int, int)> solve = [&](int le, int ri) {
            if (le >= ri) return true;
            set<pi> se = tree.solve(le, ri);
            if (sz(se) == 0) return false;

            int mid = se.begin()->second;
            if (!solve(le, mid - 1)) return false;
            if (!solve(mid + 1, ri)) return false;
            return true;
        };

        cout << (solve(0, n - 1) ? "non-boring" : "boring") << '\n';
    }


    return 0;
}