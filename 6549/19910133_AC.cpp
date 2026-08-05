#include <bits/stdc++.h>
using namespace std;
#define pb push_back
typedef long long ll;
typedef unsigned long long ull;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int nsize = 1e5+5;

stack <pll> s;

int main() {
    while (1) {
        int n;
        scanf("%d", &n);
        if (n < 1) break;
        s.push({0, 0});
        ll res = 0;
        for (int i = 1; i <= n; i++) {
            ll h;
            scanf("%lld", &h);
            res = max(res, h);
            ll w = 0;
            while ((!s.empty()) && s.top().first > h) {
                w += s.top().second;
                res = max(res, s.top().first*w);
                s.pop();
            }
            res = max(res, w*h);
            if (!s.empty()) {
                res = max(res, (w+s.top().second)*s.top().first);
            }
            s.push({h, w+1});
        }
        ll w = 0;
        while (!s.empty()) {
            w += s.top().second;
            res = max(res, w*s.top().first);
            s.pop();
        }
        printf("%lld\n", res);
    }
    return 0;
}