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
    vector<int> zip;
    for (auto &[i, j] : a) {
        cin >> i >> j;
        zip.push_back(j);
    }
    sort(all(a));


    sort(all(zip));
    zip.erase(unique(all(zip)), zip.end());

    SEG pf(0, sz(zip) - 1), sf(0, sz(zip) - 1);

    for (auto &[i, j] : a) {
        j = lower_bound(all(zip), j) - zip.begin();
        sf.update(j, 1);
    }



    int res = 0;


    for (int i = 0; i < n;) {

        int j = i;
        auto [x, y] = a[i];
        sf.update(y, -1);
        while (j < n - 1 && a[j + 1].first == a[i].first) {
            ++j;
            tie(x, y) = a[j];
            sf.update(y, -1);
        }


        while (i <= j) {
            tie(x, y) = a[i];
            res += pf.solve(y + 1, sz(zip) - 1) * sf.solve(y + 1, sz(zip) - 1);
            pf.update(y, 1);
            ++i;
        }

    }



    cout << res % (int(1e9) + 7) << '\n';




    return 0;
}