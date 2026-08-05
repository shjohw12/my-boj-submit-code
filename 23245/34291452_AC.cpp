#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;



struct SEG {
    int node_size, bias;
    vector<int> A;

    SEG(int st, int en) : node_size(en - st + 1), bias(-st), A(node_size * 2 + 5) {}

    SEG(int st, int en, auto origin) : node_size(en - st + 1), bias(-st), A(node_size * 2 + 5) {
        for (int i = node_size, j = st; j <= en; i++, j++) {
            A[i] = origin[j];
        }
        for (int i = node_size - 1; i; i--) {
            A[i] = A[i << 1] + A[i << 1 | 1];
        }
    }

    int solve(int le, int ri) {
        int ret = 0;
        for (le += node_size + bias, ri += node_size + bias; le <= ri; le >>= 1, ri >>= 1) {
            if (le & 1) {
                ret += A[le++];
            }
            if (~ri & 1) {
                ret += A[ri--];
            }
        }
        return ret;
    }

    void update(int idx, int val) {
        // A[idx += node_size + bias] = val;
//
        A[idx += node_size + bias] += val;

        for (idx >>= 1; idx; idx >>= 1) {
            A[idx] = A[idx << 1] + A[idx << 1 | 1];
        }
    }
};



signed main() {
    ios::sync_with_stdio(0); cin.tie(0);


    int n; cin >> n;
    vector<pi> a(n);
    for (int i = 0; i < n; i++) {
        cin >> a[i].first;
    }
    for (int i = 0; i < n; i++) {
        cin >> a[i].second;
    }

    sort(all(a));

    SEG pf(0, 1e6), sf(0, 1e6);

    for (int i = 0; i < n; i++) {
        sf.update(a[i].second, 1);
    }

    int res = 0;

    for (int i = 0; i < n;) {

        int j = i;
        sf.update(a[j].second, -1);
        while (j < n - 1 && a[i].first == a[j + 1].first) {
            ++j;
            sf.update(a[j].second, -1);
        }

        for (int l = i; l <= j; l++) {
            res += pf.solve(0, a[l].second - 1) * sf.solve(a[l].second + 1, 1e6);
        }

        while (i <= j) {
            pf.update(a[i].second, 1);
            ++i;
        }
    }


    cout << res << '\n';




    return 0;
}