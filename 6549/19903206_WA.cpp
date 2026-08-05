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
        ll res = 0;
        while (!s.empty()) s.pop();
        for (int i = 1; i <= n; i++) {
            ll h;
            scanf("%lld", &h);
            if (s.empty()) {
                s.push({h, i});
                res = max(res, h);
            }
            else {
                ll cnt = 1;
                while ((!s.empty()) && s.top().first >= h) {
                    cnt += s.top().second;
                    res = max(res, h * cnt);
                    s.pop();
                }
                if (!s.empty()) {
                    res = max(res, (cnt+s.top().second)*s.top().first);
                }
                s.push({h, cnt});
            }
        }
        ll cnt = 0;
        while (!s.empty()) {
            cnt += s.top().second;
            res = max(res, cnt*s.top().first);
            s.pop();
        }
        printf("%lld\n", res);
    }
    return 0;
}