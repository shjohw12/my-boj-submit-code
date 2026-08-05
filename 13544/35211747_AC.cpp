#include<bits/stdc++.h>
// #define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;



int n;
int A[100100];
vector<int> tree[100100 * 2];


int solve(int le, int ri, int k) {
    int ret = 0;
    for (le += n, ri += n; le <= ri; le >>= 1, ri >>= 1) {
        if (le & 1) {
            ret += tree[le].end() - upper_bound(all(tree[le]), k);
            ++le;
        }
        if (~ri & 1) {
            ret += tree[ri].end() - upper_bound(all(tree[ri]), k);
            --ri;
        }
    }
    return ret;
}


signed main() {
    ios::sync_with_stdio(0); cin.tie(0);


    cin >> n;
    for (int i = 0; i < n; i++) {
        cin >> A[i];
    }

    for (int i = 2 * n - 1, j = n - 1; j >= 0; --i, --j) {
        tree[i].resize(1, A[j]);
    }

    for (int i = n - 1; i >= 1; i--) {
        tree[i].resize(sz(tree[i << 1]) + sz(tree[i << 1 | 1]));
        merge(all(tree[i << 1]), all(tree[i << 1 | 1]), tree[i].begin());
    }

    int ans = 0;

    int Q; cin >> Q;

    while (Q--) {
        int i, j, k; cin >> i >> j >> k;
        i ^= ans;
        j ^= ans;
        k ^= ans;
        --i, --j;
        ans = solve(i, j, k);
        cout << ans << '\n';
    }






    return 0;
}