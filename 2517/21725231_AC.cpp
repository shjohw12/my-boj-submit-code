#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 5e5+5;

map <int, int> m;
int n, idx[N], tree[N*2];

int solve(int le, int ri) {
    int ret = 0;
    for (le+=n, ri+=n; le<=ri; le/=2, ri/=2) {
        if (le&1) ret += tree[le++];
        if (!(ri&1)) ret += tree[ri--];
    }
    return ret;
}

void update(int i) {
    for (i+=n; i>0; i/=2) tree[i] -= 1;
}

int main() {
    scanf("%d", &n);
    for (int i=1; i<=n; i++) {
        int a; scanf("%d", &a);
        m[a] = i;
    }
    int i=0;
    for (pii p : m) {
        idx[p.se] = i;
        tree[n+(i++)] = 1;
    }
    for (i=n-1; i>0; i--) {
        tree[i] = tree[i*2] + tree[i*2+1];
    }
    stack <int> res;
    for (i=n; i>=1; i--) {
        int cur = idx[i];
        int cnt = solve(0, cur-1);
        res.push(i-cnt);
        update(cur);
    }
    while (res.size()) {
        printf("%d\n", res.top());
        res.pop();
    }
    return 0;
}