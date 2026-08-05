#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 2e5+5;

bool f(pii u, pii v) {
    if (v.fi >= u.fi && v.se >= u.se) return true;
    if (v.fi >= u.se && v.se >= u.fi) return true;
    return false;
}

int main() {
    int TC;
    scanf("%d", &TC);
    for (int tc=1; tc<=TC; tc++) {
        pii gift[3];
        for (int i=0; i<3; i++) {
            int a, b;
            scanf("%d%d", &a,&b);
            if (a < b) swap(a, b);
            gift[i] = {a,b};
        }
        sort(gift, gift+3, greater<pii>());
        int le = 2, ri = 200, res = 987654321;
        for (int mid = le; mid <= ri; mid++) {
            bool flag = false;
            bool change = false;
            for (int i=1; i<=mid/2;) {
                int garo = i, sero = mid-i;
                if (change) swap(garo, sero);
                if (gift[0].fi > garo || gift[0].se > sero) {
                    if (change) i++;
                    change = !change;
                    continue;
                }
                if (gift[1].se <= sero - gift[0].se) {
                    pii p1 = {garo - gift[1].fi, sero - gift[0].se};
                    pii p2 = {garo, sero - gift[0].se - gift[1].se};
                    pii p3 = {garo - gift[0].fi, sero - gift[1].se};
                    if (f(gift[2], p1) || f(gift[2], p2) || f(gift[2], p3)) {
                        flag = true;
                        res = min(res, garo*sero);
                        break;
                    }
                }
                swap(gift[1].fi, gift[1].se);
                if (gift[1].se <= sero - gift[0].se) {
                    pii p1 = {garo - gift[1].fi, sero - gift[0].se};
                    pii p2 = {garo, sero - gift[0].se - gift[1].se};
                    pii p3 = {garo - gift[0].fi, sero - gift[1].se};
                    if (f(gift[2], p1) || f(gift[2], p2) || f(gift[2], p3)) {
                        flag = true;
                        res = min(res, garo*sero);
                        swap(gift[1].fi, gift[1].se);
                        break;
                    }
                }
                swap(gift[1].fi, gift[1].se);
                if (gift[1].se <= garo - gift[0].fi && gift[1].fi <= sero) {
                    pii p1 = {garo - gift[0].fi, sero - gift[1].fi};
                    pii p2 = {garo - gift[0].fi - gift[1].se, sero};
                    pii p3 = {garo - gift[1].se, sero - gift[0].se};
                    if (f(gift[2], p1) || f(gift[2], p2) || f(gift[2], p3)) {
                        flag = true;
                        res = min(res, garo*sero);
                        break;
                    }
                }
                swap(gift[1].fi, gift[1].se);
                if (gift[1].se <= garo - gift[0].fi && gift[1].fi <= sero) {
                    pii p1 = {garo - gift[0].fi, sero - gift[1].fi};
                    pii p2 = {garo - gift[0].fi - gift[1].se, sero};
                    pii p3 = {garo - gift[1].se, sero - gift[0].se};
                    if (f(gift[2], p1) || f(gift[2], p2) || f(gift[2], p3)) {
                        flag = true;
                        res = min(res, garo*sero);
                        swap(gift[1].fi, gift[1].se);
                        break;
                    }
                }
                swap(gift[1].fi, gift[1].se);
                if (change) i++;
                change = !change;
            }
        }
        printf("%d\n", res);
    }
    return 0;
}