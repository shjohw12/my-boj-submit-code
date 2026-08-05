#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
typedef pair <int, bool> pib;
const int N = 3005;

int n, m;
pib A[N];

pii lr(int floor, int t) {
    pib p = A[floor];
    int x = p.fi;
    if (m == x) return make_pair(0, m);
    int a = t%(m-x), r=t/(m-x), le, ri;
    if (!p.se) {
        if (r & 1) ri = m - a, le = m-x - a;
        else le = a, ri = x+a;
    }
    else {
        if (r & 1) le = a, ri = x+a;
        else ri = m - a, le = m-x - a;
    }
    return make_pair(le, ri);
}

int main() {
    scanf("%d%d", &n,&m);
    for (int i=1; i<=n; i++) {
        int a,b;
        scanf("%d%d", &a,&b);
        A[i] = {a,b};
    }
    int cur = 1, t = 0;
    while (1) {
        if (cur == n) break;
        pii curp = lr(cur, t), nextp = lr(cur+1, t);
        if (curp.fi > nextp.se || nextp.fi > curp.se) {
            t++;
            continue;
        }
        cur++;
    }
    printf("%d\n", t);
    return 0;
}