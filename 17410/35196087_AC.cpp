#include<bits/stdc++.h>
// #define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;


int A[100100];
vector<int> bucket[405];


signed main() {
    ios::sync_with_stdio(0); cin.tie(0);



    int n; cin >> n;
    for (int i = 0; i < n; i++) {
        cin >> A[i];
    }

    for (int i = 0; i < n; i++) {
        bucket[i / 300].push_back(A[i]);
    }

    for (int i = 0, lim = (n - 1) / 300; i <= lim; i++) {
        sort(all(bucket[i]));
    }

    int Q; cin >> Q;
    while (Q--) {
        int t; cin >> t;

        if (t == 1) {
            int i, v; cin >> i >> v;
            --i;
            int idx = i / 300;
            bucket[idx].erase(lower_bound(all(bucket[idx]), A[i]));
            A[i] = v;
            bucket[idx].insert(upper_bound(all(bucket[idx]), A[i]), A[i]);
        }
        else if (t == 2) {
            int i, j, k; cin >> i >> j >> k;
            --i, --j;
            int cnt = 0;
            while (i <= j && i % 300 != 0) {
                cnt += A[i] > k;
                ++i;
            }

            while (i <= j && j % 300 != 299) {
                cnt += A[j] > k;
                --j;
            }


            while (i <= j) {
                int idx = i / 300;
                cnt += bucket[idx].end() - upper_bound(all(bucket[idx]), k);
                i += 300;
            }

            cout << cnt << '\n';
        }
        else {
            throw;
        }
    }





    return 0;
}