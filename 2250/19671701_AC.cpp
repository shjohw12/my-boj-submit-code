#include <bits/stdc++.h>
using namespace std;
#define pb push_back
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

pii tree[nsize];
int dp[nsize][2];
int chd, root;
priority_queue < int, vector <int>, less <int> > max_heap[nsize];
priority_queue < int, vector <int>, greater <int> > min_heap[nsize];


int dfs(int node) {
    int left = 0, right = 0;
    if (tree[node].first > 0) {
        if (dp[node][0]) left += dp[node][0];
        else left += dfs(tree[node].first);
    }
    if (tree[node].second > 0) {
        if (dp[node][1]) right += dp[node][1];
        else right += dfs(tree[node].second);
    }
    dp[node][0] = left, dp[node][1] = right;
    if (left + right > chd) {
        chd = left + right;
        root = node;
    }
    return left + right + 1;
}

void f(int node, int left, int right, int lev) {
    max_heap[lev].push(left + dp[node][0]);
    min_heap[lev].push(left + dp[node][0]);
    if (dp[node][0] > 0) f(tree[node].first, left, left + dp[node][0] - 1, lev + 1);
    if (dp[node][1] > 0) f(tree[node].second, left + dp[node][0] + 1, right, lev + 1);
}

int main() {
    int n;
    scanf("%d", &n);
    for (int i = 0; i < n; i++) {
        int a, b, c;
        scanf(" %d %d %d", &a, &b, &c);
        tree[a] = {b, c};
    }
    for (int i = 1; i <= n; i++) {
        dfs(i);
    }
    f(root, 1, n, 1);
    int b = 0, l;
    for (int i = 1; i <= n; i++) {
        if (max_heap[i].size() > 0) {
            int t = max_heap[i].top() - min_heap[i].top() + 1;
            if (t > b) {
                b = t;
                l = i;
            }
        }
    }
    printf("%d %d", l, b);
    return 0;
}