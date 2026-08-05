#include<bits/stdc++.h>
// #define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;



struct Mintree {
    int node_size, bias;
    vector<int> A;

    Mintree(int st, int en) : node_size(en - st + 1), bias(-st), A((en - st + 1) * 2 + 5, inf) {}

    // Segtree(int st, int en, auto origin) : node_size(en - st + 1), bias(-st), A((en - st + 1) * 2 + 5) {
    //     for (int i = node_size, j = st; j <= en; i++, j++) {
    //         A[i] = origin[j];
    //     }

    //     for (int i = node_size - 1; i; i--) {
    //         A[i] = A[i << 1] + A[i << 1 | 1];
    //     }

    //     // for (int i = node_size - 1; i; i--) {
    //     //     A[i] = min(A[i << 1], A[i << 1 | 1]);
    //     // }

    //     // for (int i = node_size - 1; i; i--) {
    //     //     A[i] = max(A[i << 1], A[i << 1 | 1]);
    //     // }
    // }

    // int solve(int le, int ri) {
    //     int ret = 0;
    //     for (le += node_size + bias, ri += node_size + bias; le <= ri; le >>= 1, ri >>= 1) {
    //         if (le & 1) {
    //             ret += A[le++];
    //         }
    //         if (~ri & 1) {
    //             ret += A[ri--];
    //         }
    //     }
    //     return ret;
    // }

    int solve(int le, int ri) {
        int ret = inf;
        for (le += node_size + bias, ri += node_size + bias; le <= ri; le >>= 1, ri >>= 1) {
            if (le & 1) {
                ret = min(ret, A[le++]);
            }
            if (~ri & 1) {
                ret = min(ret, A[ri--]);
            }
        }
        return ret;
    }

    // int solve(int le, int ri) {
    //     int ret = minf;
    //     for (le += node_size + bias, ri += node_size + bias; le <= ri; le >>= 1, ri >>= 1) {
    //         if (le & 1) {
    //             ret = max(ret, A[le++]);
    //         }
    //         if (~ri & 1) {
    //             ret = max(ret, A[ri--]);
    //         }
    //     }
    //     return ret;
    // }

    void update(int idx, int val) {
        idx += node_size + bias;
        A[idx] = min(A[idx], val);

        // A[idx += node_size + bias] += val;

        for (idx >>= 1; idx; idx >>= 1) {
            // A[idx] = A[idx << 1] + A[idx << 1 | 1];

            A[idx] = min(A[idx << 1], A[idx << 1 | 1]);

            // A[idx] = max(A[idx << 1], A[idx << 1 | 1]);
        }
    }
};


struct Maxtree {
    int node_size, bias;
    vector<int> A;

    Maxtree(int st, int en) : node_size(en - st + 1), bias(-st), A((en - st + 1) * 2 + 5, minf) {}

    // Segtree(int st, int en, auto origin) : node_size(en - st + 1), bias(-st), A((en - st + 1) * 2 + 5) {
    //     for (int i = node_size, j = st; j <= en; i++, j++) {
    //         A[i] = origin[j];
    //     }

    //     for (int i = node_size - 1; i; i--) {
    //         A[i] = A[i << 1] + A[i << 1 | 1];
    //     }

    //     // for (int i = node_size - 1; i; i--) {
    //     //     A[i] = min(A[i << 1], A[i << 1 | 1]);
    //     // }

    //     // for (int i = node_size - 1; i; i--) {
    //     //     A[i] = max(A[i << 1], A[i << 1 | 1]);
    //     // }
    // }

    // int solve(int le, int ri) {
    //     int ret = 0;
    //     for (le += node_size + bias, ri += node_size + bias; le <= ri; le >>= 1, ri >>= 1) {
    //         if (le & 1) {
    //             ret += A[le++];
    //         }
    //         if (~ri & 1) {
    //             ret += A[ri--];
    //         }
    //     }
    //     return ret;
    // }

    // int solve(int le, int ri) {
    //     int ret = inf;
    //     for (le += node_size + bias, ri += node_size + bias; le <= ri; le >>= 1, ri >>= 1) {
    //         if (le & 1) {
    //             ret = min(ret, A[le++]);
    //         }
    //         if (~ri & 1) {
    //             ret = min(ret, A[ri--]);
    //         }
    //     }
    //     return ret;
    // }

    int solve(int le, int ri) {
        int ret = minf;
        for (le += node_size + bias, ri += node_size + bias; le <= ri; le >>= 1, ri >>= 1) {
            if (le & 1) {
                ret = max(ret, A[le++]);
            }
            if (~ri & 1) {
                ret = max(ret, A[ri--]);
            }
        }
        return ret;
    }

    void update(int idx, int val) {
        idx += node_size + bias;
        A[idx] = max(A[idx], val);

        // A[idx += node_size + bias] += val;

        for (idx >>= 1; idx; idx >>= 1) {
            // A[idx] = A[idx << 1] + A[idx << 1 | 1];

            // A[idx] = min(A[idx << 1], A[idx << 1 | 1]);

            A[idx] = max(A[idx << 1], A[idx << 1 | 1]);
        }
    }
};


pi A[500500];
int dp[500500];


signed main() {
    ios::sync_with_stdio(0); cin.tie(0);


    int n; cin >> n;
    if (n == 1) {
        cout << 1 << '\n';
        return 0;
    }
    for (int i = 1; i <= n; i++) {
        cin >> A[i].first >> A[i].second;
    }

    sort(A + 1, A + n + 1);

    Mintree left(1, n);
    Maxtree right(1, n);

    for (int i = 1; i <= n; i++) {
        left.update(i, i);
        int x = lower_bound(A + 1, A + i, pi(A[i].first - A[i].second, 0)) - A;
        left.update(i, left.solve(x, i));
    }

    for (int i = n; i >= 1; i--) {
        right.update(i, i);
        int x = upper_bound(A + i, A + n + 1, pi(A[i].first + A[i].second, inf)) - A - 1;
        right.update(i, right.solve(i, x));
    }

    Mintree tree(1, n);

    for (int i = n; i >= 1; i--) {
        int nxt = right.solve(i, i) + 1;
        dp[i] = dp[nxt] + 1;
        dp[i] = min(dp[i], tree.solve(1, i) + 1);
        tree.update(left.solve(i, i), dp[i + 1]);
    }

    cout << dp[1] << '\n';


    return 0;
}