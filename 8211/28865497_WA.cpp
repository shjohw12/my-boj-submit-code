#include<bits/extc++.h>
// #define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
#define x first
#define y second
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

using namespace __gnu_pbds;
template<typename T>
using ordered_set = tree<T, null_type, less<T>, rb_tree_tag, tree_order_statistics_node_update>;
// order_of_key(k) : The number of items in a set that are strictly smaller than k
// find_by_order(k) : It returns an iterator to the k-th(0-based) element


int A[400400];
vector<int> adj[400400];
ordered_set<int> se[400400];
long long dp[400400];
int root[400400];

int Find(int x) {
    return root[x] == x ? x : root[x] = Find(root[x]);
}

int dfs(int idx) {
    if (A[idx]) return idx + 1;
    adj[idx].push_back(idx + 1);
    int right = dfs(idx + 1);
    adj[idx].push_back(right);
    return dfs(right);
}

void getres(int cur) {

    if (A[cur]) {
        se[cur].insert(A[cur]);
        return;
    }

    int le = adj[cur][0], ri = adj[cur][1];

    getres(le);
    getres(ri);

    dp[cur] = dp[le] + dp[ri];

    int f1 = Find(le);
    int f2 = Find(ri);

    if (sz(se[f1]) > sz(se[f2])) swap(f1, f2);

    root[cur] = f2;

    int sz = sz(se[f1]) + sz(se[f2]);

    long long all = sz*(sz-1) / 2;

    long long cnt = 0;

    for (auto &i : se[f1]) {
        cnt += se[f2].order_of_key(i);
    }

    dp[cur] += min(cnt, all - cnt);

    for (auto &i : se[f1]) {
        se[f2].insert(i);
    }
    se[f1].clear();
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);


    int n; cin>>n;

    for (int i=1; i<=2*n-1; i++) cin>>A[i];
    dfs(1);

    iota(root+1, root+2*n+1, 1);

    getres(1);

    cout<<dp[1]<<'\n';

    return 0;
}