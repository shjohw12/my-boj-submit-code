#include<bits/stdc++.h>
// #define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;



using t3 = tuple<int, int, int>;
using t5 = tuple<int, int, int, int, int>;



const int MAXN = 400400;


struct SEG {
    int node_size, bias;
    // vector<int> A;
    array<int, MAXN * 2> A;

    void init(int st, int en) {
        if (st > en) {
            return;
        }
        node_size = en - st + 1;
        bias = -st;

        // A.resize(node_size * 2 + 5);
        // fill(all(A), 0);
        fill(all(A), inf);
        // fill(all(A), minf);
    }

    // void init(int st, int en, auto origin) {
    //     if (st > en) {
    //         return;
    //     }
    //     node_size = en - st + 1;
    //     bias = -st;

    //     for (int i = node_size, j = st; j <= en; i++, j++) {
    //         A[i] = origin[j];
    //     }
    //     for (int i = node_size - 1; i; i--) {
    //         A[i] = A[i << 1] + A[i << 1 | 1];
    //         // A[i] = min(A[i << 1], A[i << 1 | 1]);
    //         // A[i] = max(A[i << 1], A[i << 1 | 1]);
    //     }
    // }

    int solve(int le, int ri) {
        // int ret = 0;
        int ret = inf;
        // int ret = minf;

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

    void update(int idx, int val) {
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



priority_queue<int, vector<int>, greater<int>> heap[400400];

// inv[레이저 번호] = 압축 번호
int inv[400400];


signed main() {
#ifdef LOCAL
    freopen("debug.txt", "w", stderr);
    freopen("output.txt", "w", stdout);
#endif
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout << fixed << setprecision(20);

    int n, Q; cin >> n >> Q;

    vector<int> zip(n + Q);

    vector<t5> A(n + Q);

    for (int i = 0; i < n; i++) {
        auto &[y, l, r, w, idx] = A[i];
        cin >> l >> r >> y >> w;
        zip[i] = w;
        idx = i;
    }

    for (int i = 0; i < Q; i++) {
        int x, y; cin >> x >> y;
        zip[n + i] = x;
        A[n + i] = t5(y, minf, x, i, 0);
    }


    vector<vector<int>> res(Q);

    sort(all(A));

    sort(all(zip));
    zip.erase(unique(all(zip)), zip.end());

    seg.init(0, sz(zip) - 1);

    vector<t3> v;

    for (auto [y, a, b, c, d] : A) {
        while (sz(v)) {
            auto [yy, idx, r] = v.back();
            if (yy != y) {
                heap[idx].push(r);
                if (heap[idx].top() == r) {
                    seg.update(idx, r);
                    inv[r] = idx;
                }
                v.pop_back();
            }
            else {
                break;
            }
        }

        // 레이저
        if (a == minf) {
            b = lower_bound(all(zip), b) - zip.begin();

            heap[b].push(c);

            if (heap[b].top() == c) {
                seg.update(b, c);
                inv[c] = b;
            }
        }
        // 벽
        else {
            a = lower_bound(all(zip), a) - zip.begin();
            b = upper_bound(all(zip), b) - zip.begin() - 1;

            c = lower_bound(all(zip), c) - zip.begin();

            int ret = seg.solve(a, b);

            if (ret != inf) {
                // 이 벽은 ret 번 레이저에 의해 파괴됨
                res[ret].push_back(d);

                int idx = inv[ret];

                heap[idx].pop();

                if (sz(heap[idx]) == 0) {
                    seg.update(idx, inf);
                }
                else {
                    seg.update(idx, heap[idx].top());
                    inv[heap[idx].top()] = idx;
                }

                v.emplace_back(y, c, ret);
            }
        }
    }




    for (int i = 0; i < Q; i++) {
        if (sz(res[i]) == 0) {
            cout << 0 << '\n';
        }
        else {
            cout << sz(res[i]) << '\n';
            for (auto x : res[i]) {
                cout << x + 1 << ' ';
            }
            cout << '\n';
        }
    }



















    return 0;
}