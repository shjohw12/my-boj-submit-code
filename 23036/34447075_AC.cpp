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



    int n, P; cin >> n >> P;

    int res = 0;

    int S = 0;

    ordered_set<pi> se;

    se.insert(pi(0, 0));

    for (int i = 1; i <= n; i++) {
        int a; cin >> a;
        S += a;
        res += se.order_of_key(pi(S - P * i, inf));
        se.insert(pi(S - P * i, i));
    }

    cout << res << '\n';






    return 0;
}