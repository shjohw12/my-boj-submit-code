#include <bits/stdc++.h>
#pragma GCC optimize ("O3")
#pragma GCC optimize ("Ofast")
#pragma GCC optimize ("unroll-loops")
#pragma GCC target("sse,sse2,sse3,ssse3,sse4,avx,avx2")
#define pb push_back
#define fi first
#define se second
using namespace std;
using ll = long long;
using pii = pair <int, int>;
using pll = pair <ll, ll>;

int A[20005];

ll gcd(ll a, ll b) {
    return (b ? gcd(b, a%b) : a);
}

int main() {
    int n; scanf("%d", &n);
    for (int i=1; i<=n; i++) scanf("%d", A+i);
    ll res = 1;
    for (int i=1; i<=n; i++) {
        ll cur = A[i], cnt = 1;
        while (cur != i) {
            cur = A[cur];
            cnt++;
        }
        ll g = gcd(max(res, cnt), min(res, cnt));
        res = res*cnt/g;
    }
    printf("%lld\n", res);
    return 0;
}