#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef long double ld;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 105;

pii A[N];
set <int> xx, yy;
int main() {
    int n, m, t, k;
    scanf("%d%d%d%d", &n,&m,&t,&k);
    xx.insert(0); xx.insert(n); yy.insert(0); yy.insert(m);
    for (int i=0; i<t; i++) {
        int a,b;
        scanf("%d%d", &a,&b);
        A[i] = {a,b};
        xx.insert(a);
        yy.insert(b);
    }
    int res = 0, resx, resy;
    for (int x : xx) {
        for (int y : yy) {
            int cnt;
            if (x+k <= n && y+k <= m) {
                cnt = 0;
                for (int i=0; i<t; i++) {
                    if (A[i].fi >= x && A[i].fi <= x+k && A[i].se >= y && A[i].se <= y+k) cnt++;
                }
                if (cnt > res) res = cnt, resx = x, resy = y+k;
            }
            if (x-k >= 0 && y-k >= 0) {
                cnt = 0;
                for (int i=0; i<t; i++) {
                    if (A[i].fi <= x && A[i].fi >= x-k && A[i].se <= y && A[i].se >= y-k) cnt++;
                }
                if (cnt > res) res = cnt, resx = x-k, resy = y;
            }
            if (x-k >= 0 && y+k <= m) {
                cnt = 0;
                for (int i=0; i<t; i++) {
                    if (A[i].fi <= x && A[i].fi >= x-k && A[i].se >= y && A[i].se <= y+k) cnt++;
                }
                if (cnt > res) res = cnt, resx = x-k, resy = y+k;
            }
            if (x+k <= n && y-k >= 0) {
                cnt = 0;
                for (int i=0; i<t; i++) {
                    if (A[i].fi >= x && A[i].fi <= x+k && A[i].se <= y && A[i].se >= y-k) cnt++;
                }
                if (cnt > res) res = cnt, resx = x, resy = y;
            }
        }
    }
    printf("%d %d\n%d", resx, resy, res);
    return 0;
}