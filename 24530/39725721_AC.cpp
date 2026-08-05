#include<bits/stdc++.h>
// #define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;



const int MAXN = 500500;


struct SEG {
    using T = pi;

    int node_size, bias;
    // vector<T> A;
    array<T, MAXN * 2> A;

    // void init(int st, int en) {
    //     if (st > en) {
    //         return;
    //     }
    //     node_size = en - st + 1;
    //     bias = -st;

    //     // A.resize(node_size * 2 + 5);

    //     fill(A.begin(), A.begin() + node_size * 2 + 5, T());
    //     // fill(A.begin(), A.begin() + node_size * 2 + 5, inf);
    //     // fill(A.begin(), A.begin() + node_size * 2 + 5, minf);
    // }

    void init(int st, int en, auto origin) {
        if (st > en) {
            return;
        }
        node_size = en - st + 1;
        bias = -st;

        for (int i = node_size, j = st; j <= en; i++, j++) {
            A[i] = pi(origin[j], j);
        }
        for (int i = node_size - 1; i; i--) {
            // A[i] = A[i << 1] + A[i << 1 | 1];
            A[i] = min(A[i << 1], A[i << 1 | 1]);
            // A[i] = max(A[i << 1], A[i << 1 | 1]);
        }
    }

    T solve(int le, int ri) {
        // T ret = T();
        T ret = pi(inf, inf);
        // T ret = minf;

        for (le += node_size + bias, ri += node_size + bias; le <= ri; le >>= 1, ri >>= 1) {
            if (le & 1) {
                // ret += A[le];
                ret = min(ret, A[le]);
                // ret = max(ret, A[le]);
                ++le;
            }
            if (~ri & 1) {
                // ret += A[ri];
                ret = min(ret, A[ri]);
                // ret = max(ret, A[ri]);
                --ri;
            }
        }
        return ret;
    }

    void update(int idx, T val) {
        idx += node_size + bias;

        A[idx] = val;
        // A[idx] += val;

        for (idx >>= 1; idx; idx >>= 1) {
            // A[idx] = A[idx << 1] + A[idx << 1 | 1];
            A[idx] = min(A[idx << 1], A[idx << 1 | 1]);
            // A[idx] = max(A[idx << 1], A[idx << 1 | 1]);
        }
    }
} seg;





struct BIT {
    int node_size, bias;
    int all;
    // vector<int> A;
    array<int, MAXN> A;

    // void init(int st, int en) {
    //     if (st > en) {
    //         return;
    //     }
    //     node_size = en - st + 1;
    //     bias = 1 - st;

    //     // A.resize(node_size + 5);

    //     fill(all(A), 0);
    // }

    void init(int st, int en) {
        if (st > en) {
            return;
        }
        node_size = en - st + 1;
        all = en - st + 1;
        bias = 1 - st;

        fill(all(A), 1);

        // for (int i = 1, j = st; j <= en; i++, j++) {
            // A[i] = origin[j];
        // }

        for (int i = 1; i <= node_size; i++) {
            int j = i + (i & -i);
            if (j <= node_size) {
                A[j] += A[i];
            }
        }
    }

    int solve(int idx) {
        idx += bias;
        int ret = 0;
        for (; idx; idx -= idx & -idx) {
            ret += A[idx];
        }
        return ret;
    }

    void update(int idx, int val) {
        idx += bias;
        for (; idx <= node_size; idx += idx & -idx) {
            A[idx] += val;
        }
    }

    int find_kth(int k) {
        int sum = 0, pos = 0;
        for (int i = __lg(node_size); i >= 0; i--) {
            int pos_nxt = pos | (1 << i);
            if (pos_nxt < node_size && sum + A[pos_nxt] < k) {
                pos = pos_nxt;
                sum += A[pos];
            }
        }
        return pos + 1 - bias;
    }
} bit;






signed main() {
#ifdef LOCAL
    freopen("debug.txt", "w", stderr);
    freopen("output.txt", "w", stdout);
#endif
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout << fixed << setprecision(20);





    int n;
    long long K;
    cin >> n >> K;

    vector<int> a(n);

    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }

    seg.init(0, n - 1, a.begin());
    bit.init(0, n - 1);

    vector<int> res;

    for (int i = 0; i < n; i++) {
        int r = K + 1 > bit.all ? n - 1 : bit.find_kth(K + 1);

        auto [val, idx] = seg.solve(0, r);

        K -= bit.solve(idx) - 1;

        res.push_back(val);

        seg.update(idx, pi(inf, inf));
        bit.update(idx, -1);
    }

    if (K % 2 == 1) {
        bool eq = false;
        for (int i = 1; i < n; i++) {
            if (res[i] == res[i - 1]) {
                eq = true;
                break;
            }
        }

        if (eq == false) {
            swap(res[n - 1], res[n - 2]);
        }
    }

    for (auto x : res) {
        cout << x << ' ';
    }

    cout << '\n';












    return 0;
}