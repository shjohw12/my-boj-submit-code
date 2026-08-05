#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int nmax = 1e6+5;

priority_queue <pll> pq;
int main() {
    int L, n;
    ll rf, rb;
    scanf("%d%d%lld%lld", &L,&n,&rf,&rb);
    for (int i = 0; i < n; i++) {
        int x, c;
        scanf("%d%d", &x,&c);
        pq.push({c, x});
    }
    ll res = 0, point = 0;
    while (!pq.empty()) {
        pii p = pq.top();
        pq.pop();
        if (p.se <= point) continue;
        res += (p.se - point) * (rf - rb) * p.fi;
        point = p.se;
    }
    printf("%lld", res);
    return 0;
}