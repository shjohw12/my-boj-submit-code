#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
typedef tuple <int, int, int> tp;
const int N = 2e5+5;

int n, dp[105], par[105];
tp A[105];

int f(int idx) {
    if (dp[idx] >= 0) return dp[idx];
    int ret = 0;
    for (int i=1; i<=n; i++) {
        if (get<0>(A[i]) < get<0>(A[idx]) &&
        get<1>(A[i]) < get<1>(A[idx])) {
            int tmp = f(i)+get<2>(A[i]);
            if (tmp > ret) {
                ret = tmp;
                par[idx] = i;
            }
        }
    }
    return dp[idx] = ret;
}

int main() {
    scanf("%d", &n);
    for (int i=1; i<=n; i++) {
        int a,b,c; scanf("%d%d%d",&a,&b,&c);
        A[i] = {a,c,b};
    }
    A[0] = {10001, 10001, 0};
    memset(dp, -1, sizeof(dp));
    f(0);
    stack <int> res;
    for (int i=par[0]; i>0; i=par[i]) res.push(i);
    printf("%d\n", res.size());
    while (res.size()) {
        printf("%d\n", res.top());
        res.pop();
    }
    return 0;
}