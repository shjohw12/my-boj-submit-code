#include<bits/stdc++.h>
#include<ext/pb_ds/assoc_container.hpp>
#include<ext/pb_ds/tree_policy.hpp>
using namespace __gnu_pbds;
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;



template<typename T, typename U = less<T>>
using ordered_set = tree<T, null_type, U, rb_tree_tag, tree_order_statistics_node_update>;
// order_of_key(k) = The number of items in a set that are strictly smaller than k
// find_by_order(k) = It returns an iterator to the k-th(0-based) element



signed main() {
    ios::sync_with_stdio(0); cin.tie(0);


    int n, m; cin >> n >> m;
    vector<vector<int>> adj(n + 5);
    while (m--) {
        int a, b; cin >> a >> b;
        if (a > b) {
            swap(a, b);
        }
        adj[a].push_back(b);
    }

    vector<ordered_set<int>> se(n + 5);
    vector<int> res(n + 5);

    for (int i = 1; i <= n; i++) {
        if (sz(se) == 0) {
            res[i] = 1;
        }
        else {
            for (int le = 1, ri = n; le <= ri; ) {
                int mid = (le + ri) / 2;
                int cnt = se[i].order_of_key(mid + 1);

                if (cnt == mid) {
                    le = mid + 1;
                }
                else {
                    res[i] = mid;
                    ri = mid - 1;
                }
            }
        }

        for (auto nxt : adj[i]) {
            se[nxt].insert(res[i]);
        }
    }

    for (int i = 1; i <= n; i++) {
        cout << res[i] << ' ';
    }
    cout << '\n';







    return 0;
}