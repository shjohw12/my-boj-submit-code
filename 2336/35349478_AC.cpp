#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;



int A[500500];
int B[500500];
int C[500500];

int n;
int tree[500500 * 2];

void update(int idx, int val) {
    idx += n - 1;
    tree[idx] = val;
    for (idx >>= 1; idx; idx >>= 1) {
        tree[idx] = min(tree[idx << 1], tree[idx << 1 | 1]);
    }
}

int solve(int le, int ri) {
    int ret = inf;

    for (le += n - 1, ri += n - 1; le <= ri; le >>= 1, ri >>= 1) {
        if (le & 1) {
            ret = min(ret, tree[le]);
            ++le;
        }
        if (~ri & 1) {
            ret = min(ret, tree[ri]);
            --ri;
        }
    }
    return ret;
}


signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0);


    cin >> n;
    for (int i = 1; i <= n; i++) {
        int a; cin >> a;
        A[a] = i;
    }

    for (int i = 1; i <= n; i++) {
        int a; cin >> a;
        B[a] = i;
    }

    for (int i = 1; i <= n; i++) {
        int a; cin >> a;
        C[a] = i;
    }

    vector<pi> v;

    for (int i = 1; i <= n; i++) {
        v.push_back(pi(C[i], i));
    }

    sort(all(v));


    memset(tree, 0x3f, sizeof(tree));

    int res = 0;

    for (auto [_, x] : v) {
        int ret = solve(1, B[x]);
        if (ret > A[x]) {
            ++res;
        }
        update(B[x], A[x]);
    }

    cout << res << '\n';









    return 0;
}