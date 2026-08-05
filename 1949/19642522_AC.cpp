#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define mp make_pair
#define Swap(x, y, Type) { \
    Type Tmp = (x); \
    (x) = (y); \
    (y) = Tmp; \
}
typedef long long ll;
typedef unsigned long long ull;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int nsize = 1e4+1;

int A[nsize];
int dp[nsize][2];
vector <int> tree[nsize];
vector <int> directed[nsize];
bool visited[nsize];

void dfs(int node) {
    visited[node] = true;
    for (int chd : tree[node]) {
        if (!visited[chd]) {
            directed[node].pb(chd);
            dfs(chd);
        }
    }
}

int f(int node, bool color) {
    if (directed[node].size() == 0) {
        return color ? A[node] : 0;
    }
    if (dp[node][color]) return dp[node][color];
    int res = color ? A[node] : 0;
    for (int chd : directed[node]) {
        if (color) {
            res += f(chd, false);
        }
        else {
            res += max(f(chd, true), f(chd, false));
        }
    }
    return dp[node][color] = res;
}

int main() {
    int n;
    scanf("%d", &n);
    for (int i = 1; i <= n; i++) {
        scanf(" %d", A+i);
    }
    while (--n) {
        int a, b;
        scanf(" %d %d", &a, &b);
        tree[a].pb(b);
        tree[b].pb(a);
    }
    dfs(1);
    printf("%d", max(f(1, true), f(1, false)));
    return 0;
}