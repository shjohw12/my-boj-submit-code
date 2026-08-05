#include <bits/stdc++.h>
using namespace std;
#define pb push_back
typedef long long ll;
typedef unsigned long long ull;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int nsize = 2e5+5;

vector <int> tree[nsize];
int A[nsize];
int dp[nsize][2];

int dfs(int node, bool mento) {
    if (dp[node][mento] >= 0) return dp[node][mento];
    int res = 0;
    if (mento) {
        auto it = tree[node].begin();
        for (; it != tree[node].end(); it++) {
            int tmp = 0;
            auto jt = tree[node].begin();
            for (; jt != tree[node].end(); jt++) {
                if (it == jt) tmp += dfs(*jt, false) + A[node] * A[*jt];
                else tmp += max(dfs(*jt, false), dfs(*jt, true));
            }
            res = max(res, tmp);
        }
    }
    else {
        for (int chd : tree[node]) res += max(dfs(chd, false), dfs(chd, true));
    }
    return dp[node][mento] = res;
}


int main() {
    int n;
    scanf("%d", &n);
    for (int i = 2; i <= n; i++) {
        int p;
        scanf(" %d", &p);
        tree[p].pb(i);
    }
    for (int i = 1; i <= n; i++) {
        int a;
        scanf(" %d", &a);
        A[i] = a;
    }
    memset(dp, -1, sizeof(dp));
    int res = 0;
    for (int i = 1; i <= n; i++) {
        res = max(res, max(dfs(i, false), dfs(i, true)));
    }
    printf("%d", res);
    return 0;
}